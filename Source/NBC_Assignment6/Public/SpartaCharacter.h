// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SpartaCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

// Enhanced Input에서 액션 값 받을 때 사용하는 구조체
struct FInputActionValue;

UCLASS()
class NBC_ASSIGNMENT6_API ASpartaCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASpartaCharacter();

public:
    UPROPERTY(VisibleANywhere, BlueprintReadOnly, Category = "Camera|Components")
    USpringArmComponent* SpringArmComp;
    
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera|Components")
    UCameraComponent* CameraComp;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UFUNCTION()
    void Move(const FInputActionValue& value);
    UFUNCTION()
    void StartJump(const FInputActionValue& value);
    UFUNCTION()
    void StopJump(const FInputActionValue& value);
    UFUNCTION()
    void Look(const FInputActionValue& value);
    UFUNCTION()
    void StartSprint(const FInputActionValue& value);
    UFUNCTION()
    void StopSprint(const FInputActionValue& value);

private:
    float WalkSpeed;
    float SprintSpeed;
    float SprintSpeedMultiplier;
};
