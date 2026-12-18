#include "Component/DirectionalAnimationComponent.h"

#include "Camera/PlayerCameraManager.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "PaperFlipbook.h"
#include "PaperFlipbookComponent.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#endif

namespace
{
// 정면을 0번으로 두고 가장 가까운 방향 구간으로 반올림한다.
int32 GetDirectionIndex(double RelativeYaw, int32 SectorCount)
{
	const double Step = 360.0 / SectorCount;
	return FMath::FloorToInt32((FRotator::ClampAxis(RelativeYaw) + Step * 0.5) / Step) % SectorCount;
}

// 클립 길이가 달라도 같은 재생 비율을 유지할 수 있도록 0~1 위상으로 진행한다.
double AdvanceCycle(double Phase, double DeltaTime, double Duration)
{
	return FMath::Fmod(Phase + DeltaTime / Duration, 1.0);
}

// 플립북 교체 시에도 재생 위치는 이 컴포넌트만 제어한다.
UPaperFlipbook* GetValidFront(const UDirectionalFlipbookSet* Set)
{
	if (!IsValid(Set) || Set->Directions.IsEmpty() || !IsValid(Set->Directions[0]))
	{
		return nullptr;
	}

	UPaperFlipbook* Front = Set->Directions[0].Get();
	return Front->GetTotalDuration() > 0.0f ? Front : nullptr;
}
}

// 이동 컴포넌트와 카메라 갱신 이후에 렌더링할 프레임을 선택한다.
UDirectionalAnimationComponent::UDirectionalAnimationComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bAllowTickOnDedicatedServer = false;
	PrimaryComponentTick.TickGroup = TG_PostUpdateWork;
}

// 기존 Paper2D 표시 컴포넌트의 자동 재생을 중지하고 Idle부터 표시한다.
void UDirectionalAnimationComponent::BeginPlay()
{
	Super::BeginPlay();

	// 이전에 레벨에 배치된 인스턴스도 미설정 시 BP 클래스의 매핑을 사용한다.
	if (RunSets.IsEmpty())
	{
		UObject* OwnerDefaults = GetOwner()->GetClass()->GetDefaultObject();
		const UDirectionalAnimationComponent* ComponentDefaults = Cast<UDirectionalAnimationComponent>(OwnerDefaults->GetDefaultSubobjectByName(GetFName()));
		if (ComponentDefaults)
		{
			RunSets = ComponentDefaults->RunSets;
		}
	}

	Display = GetOwner()->FindComponentByClass<UPaperFlipbookComponent>();
	UPaperFlipbook* Front = GetValidFront(IdleSet);
	if (!IsValid(Display) || !Front)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s needs a PaperFlipbookComponent and a valid front Idle flipbook."), *GetNameSafe(GetOwner()));
		SetComponentTickEnabled(false);
		return;
	}

	ActiveSet = IdleSet;
	BaseDisplayLocation = Display->GetRelativeLocation();
	Display->SetRelativeLocation(BaseDisplayLocation + Display->GetRelativeTransform().TransformVector(FVector(0.0, 0.0, IdleSet->SpriteHeightOffset)));
	Display->Stop();
	Display->SetFlipbook(Front);
}

// 수평 이동으로 동작을 선택하고, 카메라 각도로 해당 동작의 시점을 선택한다.
void UDirectionalAnimationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!IsValid(Display))
	{
		return;
	}

	const AActor* Owner = GetOwner();
	const double ActorYaw = Owner->GetActorRotation().Yaw;
	const FVector Velocity = Owner->GetVelocity();
	UDirectionalFlipbookSet* NextSet = IdleSet.Get();
	UPaperFlipbook* Front = GetValidFront(NextSet);
	if (!Front)
	{
		return;
	}

	bool bNextRunning = false;
	if (Velocity.SizeSquared2D() > FMath::Square(static_cast<double>(RunSpeedThreshold)))
	{
		const int32 MoveIndex = GetDirectionIndex(FMath::RadiansToDegrees(FMath::Atan2(Velocity.Y, Velocity.X)) - ActorYaw, 8);
		if (const TObjectPtr<UDirectionalFlipbookSet>* RunSet = RunSets.Find(static_cast<EDirectionalMove>(MoveIndex)))
		{
			if (UPaperFlipbook* RunFront = GetValidFront(RunSet->Get()))
			{
				NextSet = RunSet->Get();
				Front = RunFront;
				bNextRunning = true;
			}
		}
	}

	const int32 ViewCount = NextSet->Directions.Num();
	if (const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0))
	{
		const FVector ToCamera = Camera->GetCameraLocation() - Owner->GetActorLocation();
		if (ToCamera.SizeSquared2D() > UE_SMALL_NUMBER)
		{
			ViewIndex = GetDirectionIndex(FMath::RadiansToDegrees(FMath::Atan2(ToCamera.Y, ToCamera.X)) - ActorYaw, ViewCount);
		}
	}

	ViewIndex %= ViewCount;
	UPaperFlipbook* Next = NextSet->Directions[ViewIndex].Get();
	if (!IsValid(Next) || Next->GetTotalDuration() <= 0.0f)
	{
		Next = Front;
	}

	if (bNextRunning != bIsRunning)
	{
		CyclePhase = 0.0;
	}
	else
	{
		CyclePhase = AdvanceCycle(CyclePhase, DeltaTime, Front->GetTotalDuration());
	}

	if (ActiveSet != NextSet)
	{
		// 초기 표시 위치를 기준으로 계산해 전환을 반복해도 보정값이 누적되지 않는다.
		const FVector HeightCorrection = Display->GetRelativeTransform().TransformVector(FVector(0.0, 0.0, NextSet->SpriteHeightOffset));
		Display->SetRelativeLocation(BaseDisplayLocation + HeightCorrection);
		ActiveSet = NextSet;
	}
	bIsRunning = bNextRunning;
	if (Display->GetFlipbook() != Next)
	{
		Display->SetFlipbook(Next);
	}

	Display->SetPlaybackPosition(static_cast<float>(CyclePhase * Next->GetTotalDuration()), false);
}

#if WITH_DEV_AUTOMATION_TESTS
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDirectionalFlipbookPlaybackTest, "Project25d.Mio.DirectionalFlipbookPlayback", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

// 이동 방향, 카메라 경계, 플립북 교체 시 재생 비율을 검증한다.
bool FDirectionalFlipbookPlaybackTest::RunTest(const FString& Parameters)
{
	for (int32 Index = 0; Index < 8; ++Index)
	{
		TestEqual(FString::Printf(TEXT("Move sector %d"), Index), GetDirectionIndex(Index * 45.0, 8), Index);
	}

	for (int32 Index = 0; Index < 16; ++Index)
	{
		TestEqual(FString::Printf(TEXT("Camera sector %d"), Index), GetDirectionIndex(Index * 22.5, 16), Index);
	}

	TestEqual(TEXT("Last camera sector"), GetDirectionIndex(-11.26, 16), 15);
	TestEqual(TEXT("Camera seam toward zero"), GetDirectionIndex(-11.24, 16), 0);
	TestEqual(TEXT("Camera seam from positive yaw"), GetDirectionIndex(359.9, 16), 0);
	TestTrue(TEXT("Same phase after switching views or run banks"), FMath::IsNearlyEqual(AdvanceCycle(0.625, 0.0, 3.0), 0.625));
	TestTrue(TEXT("Loop wraps without losing elapsed time"), FMath::IsNearlyEqual(AdvanceCycle(0.875, 0.75, 3.0), 0.125));
	return true;
}
#endif