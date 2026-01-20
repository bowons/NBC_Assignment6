// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DisappearPlatform.generated.h"

UCLASS()
class NBC_ASSIGNMENT6_API ADisappearPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADisappearPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

protected:
    void StartDisappear();
    void ReappearPlatform();
    void DisappearPlatform();

    UFUNCTION()
    void OnPlatformHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
                       UPrimitiveComponent* OtherComp, FVector NormalImpulse,
                       const FHitResult& Hit);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Components")
    USceneComponent* SceneRoot;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Components")
    UStaticMeshComponent* PlatformMesh;

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Disappear")
    float DisappearDelay = 5.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Disappear")
    float ReappearDelay = 5.f;
    FTimerHandle DisappearTimerHandle;
    FTimerHandle ReappearTimerHandle;

    bool bIsVisible = true;

public:
    void SetDisappearDelay(float Delay) { DisappearDelay = Delay; }
    void SetReappearDelay(float Delay) { ReappearDelay = Delay; }
};
