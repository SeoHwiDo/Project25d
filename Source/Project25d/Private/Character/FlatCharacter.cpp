// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/FlatCharacter.h"

#include "PaperFlipbookComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Component/DirectionalAnimationComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AFlatCharacter::AFlatCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	//틱 순서를 카메라 갱신 뒤로 설정
	PrimaryActorTick.TickGroup = TG_PostUpdateWork;

	// 카메라 회전과 캐릭터 기준 방향을 분리해 8방향 이동을 재생한다.
	bUseControllerRotationYaw = false;
	CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
	CameraArm->SetupAttachment(GetCapsuleComponent());
	CameraArm->TargetArmLength = 325.0f;
	CameraArm->TargetOffset = FVector(0.0, 0.0, 45.0);
	CameraArm->bUsePawnControlRotation = true;

	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
	ViewCamera->SetupAttachment(CameraArm, USpringArmComponent::SocketName);
	ViewCamera->bUsePawnControlRotation = false;
	
	BillboardPivot = CreateDefaultSubobject<USceneComponent>(TEXT("BillboardPivot"));
	BillboardPivot->SetupAttachment(GetCapsuleComponent());

	DisplayFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("DisplayFlipbook"));
	DisplayFlipbook->SetupAttachment(BillboardPivot);
	DisplayFlipbook->SetRelativeRotation(FRotator(0.0, -90.0, 0.0));
	DisplayFlipbook->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	DisplayFlipbook->SetCastShadow(true);
	
	DirectionalAnimation = CreateDefaultSubobject<UDirectionalAnimationComponent>(TEXT("DirectionalAnimation"));
}

// Called when the game starts or when spawned
void AFlatCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFlatCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (GetNetMode() == NM_DedicatedServer)
	{
		return;
	}

	const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0);
	if (!Camera)
	{
		return;
	}

	FVector ToCamera = Camera->GetCameraLocation() - BillboardPivot->GetComponentLocation();
	ToCamera.Z = 0.0;

	if (!ToCamera.IsNearlyZero())
	{
		BillboardPivot->SetWorldRotation(FRotator(0.0, ToCamera.Rotation().Yaw, 0.0));
	}
}

// Called to bind functionality to input
void AFlatCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

