// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "FlatCharacter.generated.h"
class USceneComponent;
class USpringArmComponent;
class UCameraComponent;
class UPaperFlipbookComponent;
class UDirectionalAnimationComponent;
UCLASS()
class PROJECT25D_API AFlatCharacter : public ABaseCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AFlatCharacter();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> ViewCamera;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UPROPERTY(VisibleAnywhere, Category = "Animation")
	TObjectPtr<UPaperFlipbookComponent> DisplayFlipbook;

	UPROPERTY(VisibleAnywhere, Category = "Animation")
	TObjectPtr<UDirectionalAnimationComponent> DirectionalAnimation;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<USceneComponent> BillboardPivot;
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
