#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/DataAsset.h"
#include "DirectionalAnimationComponent.generated.h"

class UPaperFlipbook;
class UPaperFlipbookComponent;

// 카메라 시점에 따라 재생할 플립북 배열. 정면을 0번으로 사용한다.
UCLASS(BlueprintType)
class PROJECT25D_API UDirectionalFlipbookSet : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Animation")
	TArray<TObjectPtr<UPaperFlipbook>> Directions;

	// 원본 스크린 스프라이트 스케일 1에서의 수직 보정값(cm).
	UPROPERTY(EditAnywhere, Category = "Animation", meta = (Units = "cm"))
	float SpriteHeightOffset = 0.0f;
};

UENUM(BlueprintType)
enum class EDirectionalMove : uint8
{
	Forward,
	ForwardRight,
	Right,
	BackRight,
	Backward,
	BackLeft,
	Left,
	ForwardLeft
};

UCLASS(ClassGroup = (Animation), meta = (BlueprintSpawnableComponent))
class PROJECT25D_API UDirectionalAnimationComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDirectionalAnimationComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UDirectionalFlipbookSet> IdleSet;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TMap<EDirectionalMove, TObjectPtr<UDirectionalFlipbookSet>> RunSets;

	UPROPERTY(EditDefaultsOnly, Category = "Animation", meta = (ClampMin = "0.0", Units = "cm/s"))
	float RunSpeedThreshold = 10.0f;

	UPROPERTY(Transient)
	TObjectPtr<UPaperFlipbookComponent> Display;

	UPROPERTY(Transient)
	TObjectPtr<UDirectionalFlipbookSet> ActiveSet;

	FVector BaseDisplayLocation = FVector::ZeroVector;
	int32 ViewIndex = 0;
	double CyclePhase = 0.0;
	bool bIsRunning = false;
};