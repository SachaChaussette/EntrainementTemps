// Fill out your copyright notice in the Description page of Project Settings.


#include "ET_MovementComponent.h"

UET_MovementComponent::UET_MovementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}


void UET_MovementComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
}


void UET_MovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UET_MovementComponent::Init()
{
	owner = Cast<APawn>(GetOwner());
}

void UET_MovementComponent::Move(const FInputActionValue& _value)
{
	const FVector2D& _dir = _value.Get<FVector2D>();

	onMovement.Broadcast(_dir);

	const float _deltaTime = GetWorld()->DeltaTimeSeconds;
	const FVector& _fwd = owner->GetActorForwardVector() * _dir.Y * moveSpeed * _deltaTime;
	const FVector& _rgt = owner->GetActorRightVector() * _dir.X * moveSpeed * _deltaTime;

	owner->SetActorLocation(owner->GetActorLocation() + _fwd + _rgt);
}

void UET_MovementComponent::Rotate(const FInputActionValue& _value)
{
	const float _rotateValue = _value.Get<float>();

	owner->AddControllerYawInput(_rotateValue * rotateSpeed * GetWorld()->DeltaTimeSeconds);
	UE_LOG(LogTemp, Warning, TEXT("%f"), _rotateValue);
}

void UET_MovementComponent::UpdateSpeed(const FInputActionValue& _value)
{
	const bool _status = _value.Get<bool>();

	moveSpeed = _status ? runningSpeed : baseSpeed;
	onRunning.Broadcast(_status);
}

