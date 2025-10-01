// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputMappingContext.h"
#include "PlayerPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UET_MovementComponent;

UCLASS()
class ENTRAINEMENTTEMPS_API APlayerPawn : public APawn
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	TObjectPtr<USkeletalMeshComponent> skeletal = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<USpringArmComponent> springArm = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCameraComponent> camera = nullptr;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UInputMappingContext> context = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UInputAction> inputMove = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UInputAction> inputCamera = nullptr;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UInputAction> inputRun = nullptr;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UET_MovementComponent> movement = nullptr;

public:
	APlayerPawn();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Init();
public:	

};
