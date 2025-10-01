// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InputAction.h"
#include "ET_MovementComponent.generated.h"



UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ENTRAINEMENTTEMPS_API UET_MovementComponent : public UActorComponent
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMovement, FVector2D, _value);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRunning, bool, _status);
protected:
	UPROPERTY(BlueprintAssignable)
	FOnMovement onMovement;
	UPROPERTY(BlueprintAssignable)
	FOnRunning onRunning;

private:

	UPROPERTY(EditAnywhere)
	TObjectPtr<APawn> owner = nullptr;
	UPROPERTY(EditAnywhere)
	float moveSpeed = 400.0f;
	UPROPERTY(EditAnywhere)
	float baseSpeed = 200.0f;
	UPROPERTY(EditAnywhere)
	float runningSpeed = 800.0f;

	UPROPERTY(EditAnywhere)
	float rotateSpeed = 50.0f;

public:
	FOnMovement& OnMovement()
	{
		return onMovement;
	}
	FOnRunning& OnRunning()
	{
		return onRunning;
	}

public:	
	UET_MovementComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void Init();
public:	
	void Move(const FInputActionValue& _value);
	void Rotate(const FInputActionValue& _value);
	void UpdateSpeed(const FInputActionValue& _value);
		
};
