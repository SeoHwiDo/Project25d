// Fill out your copyright notice in the Description page of Project Settings.

#include "GameSystem/BasePlayerController.h"

#include "DataAsset/DataAsset_InputConfig.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Pawn.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "NativeGameplayTags.h"

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Input_Move, "InputTag.Move");
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Input_Look, "InputTag.Look");

// 프로젝트 입력 DA에서 매핑 컨텍스트와 태그별 액션을 읽어 등록한다.
void ABasePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);
	if (!InputSubsystem || !EnhancedInput)
	{
		return;
	}

	if (!IsValid(InputConfigDataAsset) || !IsValid(InputConfigDataAsset->DefaultMappingContext))
	{
		UE_LOG(LogTemp, Warning, TEXT("%s needs an input config data asset with a mapping context."), *GetNameSafe(this));
		return;
	}

	const UInputAction* MoveAction = InputConfigDataAsset->FindNativeInputActionByTag(TAG_Input_Move);
	const UInputAction* LookAction = InputConfigDataAsset->FindNativeInputActionByTag(TAG_Input_Look);
	if (!IsValid(MoveAction) || !IsValid(LookAction))
	{
		UE_LOG(LogTemp, Warning, TEXT("%s needs InputTag.Move and InputTag.Look actions."), *GetNameSafe(InputConfigDataAsset));
		return;
	}

	AppliedInputSubsystem = InputSubsystem;
	AppliedMappingContext = InputConfigDataAsset->DefaultMappingContext;
	InputSubsystem->AddMappingContext(AppliedMappingContext, 0);
	EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Input_Move);
	EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Input_Look);
}

// 컨트롤러가 종료되면 로컬 플레이어에게 등록한 매핑 컨텍스트를 해제한다.
void ABasePlayerController::EndPlay(const EEndPlayReason::Type _EndPlayReason)
{
	if (AppliedInputSubsystem.IsValid() && IsValid(AppliedMappingContext))
	{
		AppliedInputSubsystem->RemoveMappingContext(AppliedMappingContext);
	}

	Super::EndPlay(_EndPlayReason);
}

// 카메라 수평 방향을 기준으로 조종 중인 폰을 이동한다.
void ABasePlayerController::Input_Move(const FInputActionValue& _InputActionValue)
{
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn)
	{
		return;
	}

	FVector2D Move = _InputActionValue.Get<FVector2D>();
	if (Move.SizeSquared() > 1.0)
	{
		Move.Normalize();
	}

	const FRotationMatrix CameraYaw(FRotator(0.0, GetControlRotation().Yaw, 0.0));
	ControlledPawn->AddMovementInput(CameraYaw.GetUnitAxis(EAxis::X), Move.Y);
	ControlledPawn->AddMovementInput(CameraYaw.GetUnitAxis(EAxis::Y), Move.X);
}

// 카메라 회전만 입력하고 스프라이트의 시점 선택은 기존 컴포넌트에 맡긴다.
void ABasePlayerController::Input_Look(const FInputActionValue& _InputActionValue)
{
	const FVector2D Look = _InputActionValue.Get<FVector2D>();
	AddYawInput(Look.X * LookSensitivity);
	AddPitchInput(-Look.Y * LookSensitivity);
}