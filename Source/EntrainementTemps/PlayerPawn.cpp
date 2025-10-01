// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerPawn.h"
#include "ET_MovementComponent.h"
#include "GameFrameWork/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include <EnhancedInputSubsystems.h>
#include <EnhancedInputComponent.h>

APlayerPawn::APlayerPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	skeletal = CreateDefaultSubobject<USkeletalMeshComponent>("Skeleton");
	springArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	movement = CreateDefaultSubobject<UET_MovementComponent>("Movement");

	skeletal->SetupAttachment(RootComponent);
	springArm->SetupAttachment(RootComponent);
	camera->SetupAttachment(springArm);
	AddOwnedComponent(movement);
}

void APlayerPawn::BeginPlay()
{
	Super::BeginPlay();
	Init();
}

void APlayerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* _compo = Cast< UEnhancedInputComponent>(PlayerInputComponent))
	{
		_compo->BindAction(inputMove, ETriggerEvent::Triggered, movement.Get(), &UET_MovementComponent::Move);
		_compo->BindAction(inputMove, ETriggerEvent::Completed, movement.Get(), &UET_MovementComponent::Move);
		_compo->BindAction(inputCamera, ETriggerEvent::Triggered, movement.Get(), &UET_MovementComponent::Rotate);
		_compo->BindAction(inputRun, ETriggerEvent::Triggered, movement.Get(), &UET_MovementComponent::UpdateSpeed);
		_compo->BindAction(inputRun, ETriggerEvent::Completed, movement.Get(), &UET_MovementComponent::UpdateSpeed);
	}
}

void APlayerPawn::Init()
{
	ULocalPlayer* _localPlayer = GetWorld()->GetFirstLocalPlayerFromController();

	UEnhancedInputLocalPlayerSubsystem* _sys = _localPlayer->GetSubsystem< UEnhancedInputLocalPlayerSubsystem>();

	_sys->AddMappingContext(context, 0);
}

