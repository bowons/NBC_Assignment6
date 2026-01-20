// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UCLASS()
class NBC_ASSIGNMENT6_API AMovingPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMovingPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
    void MovingPlatform(float DeltaTime);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Components")
    USceneComponent* SceneRoot;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Components")
    UStaticMeshComponent* PlatformMesh;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Movement")
    FVector StartLocation;

    // 이동 속도
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Movement")
    float MoveSpeed = 100.f;

    // 이동 범위
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Movement")
    float MaxRange = 250.f;

    // 이동 방향 축
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Movement")
    FVector MoveAxis = FVector(1, 0, 0); // Default - X축

    // 현재 이동방향 (1: 정방향, -1: 역방향)
    int32 CurrentDirection = 1;

public:
    void SetMoveSpeed(float Speed) { MoveSpeed = Speed; }
    void SetMaxRange(float Range) { MaxRange = Range; }
    void SetMoveAxis(FVector Axis) { MoveAxis = Axis; }
};
