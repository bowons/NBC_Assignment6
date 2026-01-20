// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RotatingPlatform.generated.h"

UCLASS()
class NBC_ASSIGNMENT6_API ARotatingPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARotatingPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
    void RotatingPlatform(float DeltaTime);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Components")
    USceneComponent* SceneRoot;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Components")
    UStaticMeshComponent* PlatformMesh;

    // 회전 속도 (도/초)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Rotation")
    float RotationSpeed = 90.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Rotation")
    FRotator RotationAxis = FRotator(0, 1, 0);

public:
    void SetRotationSpeed(float Speed) { RotationSpeed = Speed; }
    void SetRotationAxis(FRotator Axis) { RotationAxis = Axis; }
};
