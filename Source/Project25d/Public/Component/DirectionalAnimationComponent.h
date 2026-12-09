#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/DataAsset.h"
#include "DirectionalAnimationComponent.generated.h"

class UPaperFlipbook;
class UPaperFlipbookComponent;

//시야 각도별 보여질 플립북 배열.
//인덱스값을 시계 방향으로 생각해도 무방
UCLASS(BlueprintType)
class PROJECT25D_API UDirectionalFlipbookSet : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Animation")
	TArray<TObjectPtr<UPaperFlipbook>> Directions;
};

UCLASS(ClassGroup = (Animation), meta = (BlueprintSpawnableComponent))
class PROJECT25D_API UDirectionalAnimationComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDirectionalAnimationComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UDirectionalFlipbookSet> IdleSet;

	UPROPERTY(Transient)
	TObjectPtr<UPaperFlipbookComponent> Display;

	float IdleTime = 0.0f;
	float LoopDuration = 0.0f;
};