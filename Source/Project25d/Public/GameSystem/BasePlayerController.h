// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BasePlayerController.generated.h"


class UCameraComponent;
class USpringArmComponent;
class UDataAsset_InputConfig;
class UEnhancedInputComponent;
class UEnhancedInputLocalPlayerSubsystem;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

UCLASS()
class PROJECT25D_API ABasePlayerController : public APlayerController
{
	GENERATED_BODY()
protected:
	// 로컬 플레이어의 이동과 시점 입력을 등록한다.
	virtual void SetupInputComponent() override;
	virtual void EndPlay(const EEndPlayReason::Type _EndPlayReason) override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = "CharacterData", meta = (AllowPrivateAccess = "true"))
	UDataAsset_InputConfig* InputConfigDataAsset;

	void Input_Look(const FInputActionValue& _InputActionValue);
	void Input_Move(const FInputActionValue& _InputActionValue);
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (ClampMin = "0.0"))
	float LookSensitivity = 1.0f;

	TWeakObjectPtr<UEnhancedInputLocalPlayerSubsystem> AppliedInputSubsystem;

	UPROPERTY(Transient)
	TObjectPtr<UInputMappingContext> AppliedMappingContext;

	UPROPERTY(VisibleAnyWhere, BlueprintReadOnly, category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnyWhere, BlueprintReadOnly, category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
};
