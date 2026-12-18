// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "DataAsset_InputConfig.generated.h"

class UInputAction;
class UInputMappingContext;

USTRUCT(BlueprintType)
struct FBaseInputActionConfig
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere,BlueprintReadOnly,meta=(Categories="InputTag"))
	FGameplayTag InputTag;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,meta=(Categories="InputAction"))
	UInputAction* InputAction = nullptr;
	bool IsValid() const
	{
		return InputTag.IsValid()&&InputAction;
	}
};
UCLASS()
class PROJECT25D_API UDataAsset_InputConfig : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	UInputMappingContext* DefaultMappingContext = nullptr;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,meta=(TitleProperty="InputTag"))
	TArray<FBaseInputActionConfig> NativeInputActions;
	
	//무기장착
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FBaseInputActionConfig> AbilityInputActions;
	
	UInputAction* FindNativeInputActionByTag(const FGameplayTag& InInputTag) const;
};
