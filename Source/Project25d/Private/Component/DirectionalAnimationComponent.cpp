#include "Component/DirectionalAnimationComponent.h"

#include "Camera/PlayerCameraManager.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "PaperFlipbook.h"
#include "PaperFlipbookComponent.h"

UDirectionalAnimationComponent::UDirectionalAnimationComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bAllowTickOnDedicatedServer = false;
    PrimaryComponentTick.TickGroup = TG_PostUpdateWork;
}

void UDirectionalAnimationComponent::BeginPlay()
{
    Super::BeginPlay();

    Display = GetOwner()->FindComponentByClass<UPaperFlipbookComponent>();

    if (IdleSet && !IdleSet->Directions.IsEmpty() && IdleSet->Directions[0])
    {
        LoopDuration = IdleSet->Directions[0]->GetTotalDuration();
    }

    if (!Display || LoopDuration <= 0.0f)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("%s needs a PaperFlipbookComponent and a valid front Idle flipbook."),
            *GetNameSafe(GetOwner()));
        SetComponentTickEnabled(false);
        return;
    }

    Display->Stop(); // 재생 시간은 이 컴포넌트 한 곳에서 관리한다.
    Display->SetFlipbook(IdleSet->Directions[0].Get());
}

void UDirectionalAnimationComponent::TickComponent(float DeltaTime, ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    //전체 사이클중 현재 가리킬 플립 이미지 순서
    IdleTime = FMath::Fmod(IdleTime + DeltaTime, LoopDuration);

    const APlayerCameraManager* P25Camera = UGameplayStatics::GetPlayerCameraManager(this, 0);
    if (!P25Camera)
    {
        return;
    }

    const AActor* FlatCharacter = GetOwner();
    FVector ToCamera = P25Camera->GetCameraLocation() - FlatCharacter->GetActorLocation();
    //todo:추후 위에서 볼때도 대응하도록 구현 예정
    ToCamera.Z = 0.0;

    if (!ToCamera.IsNearlyZero())
    {
        //캐릭터 정면 규정
        const double ViewYaw = ToCamera.Rotation().Yaw;
        const double RelativeYaw = FRotator::ClampAxis(ViewYaw - FlatCharacter->GetActorRotation().Yaw);

        const int32 Count = IdleSet->Directions.Num();
        const double Step = 360.0 / Count;
        //현재 각도에 따른 해당 인덱스로 접근해서 알맞는 플립북 재생
        const int32 Index = FMath::FloorToInt32((RelativeYaw + Step * 0.5) / Step) % Count;
        UPaperFlipbook* Next = IdleSet->Directions[Index].Get();
        if (Next && Next != Display->GetFlipbook())
        {
            Display->SetFlipbook(Next);
        }
       
    }
    Display->SetPlaybackPosition(IdleTime, false);
}