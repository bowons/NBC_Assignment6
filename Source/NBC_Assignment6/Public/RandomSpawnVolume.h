// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RandomSpawnVolume.generated.h"

UCLASS()
class NBC_ASSIGNMENT6_API ARandomSpawnVolume : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARandomSpawnVolume();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

protected:
    // 스폰 범위 지정 BoxComponent
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UBoxComponent* SpawnBox;

    // 스폰할 액터 클래스들
    UPROPERTY(EditDefaultsOnly, Category = "RandomSpawn|PlatformClasses")
    TSubclassOf<class ARotatingPlatform> RotatingPlatformClass;

    UPROPERTY(EditDefaultsOnly, Category = "RandomSpawn|PlatformClasses")
    TSubclassOf<class ADisappearPlatform> DisappearPlatformClass;

protected:
    // 랜덤 속성 범위
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RandomSpawn|RotatingPlatform")
    FVector2D RotationSpeedRange = FVector2D(30.f, 180.f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RandomSpawn|DisappearPlatform")
    FVector2D DisappearDelayRange = FVector2D(3.f, 5.f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RandomSpawn|DisappearPlatform")
    FVector2D ReappearDelayRange = FVector2D(2.f, 4.f);

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RandomSpawn|SpawnCount")
    int32 NumRotatingPlatforms = 3;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RandomSpawn|SpawnCount")
    int32 NumDisappearPlatforms = 3;

    // 스폰된 액터들을 추적
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RandomSpawn|Runtime")
    TArray<AActor*> SpawnedPlatforms;

private:
    // 랜덤 스폰 시스템
    void SpawnRandomPuzzle();
    FVector GetRandomLocationInVolume();

    void SpawnRandomRotatingPlatforms();
    void SpawnRandomDisappearPlatforms();

public:

    // 스폰된 모든 플랫폼 제거
    //UFUNCTION(BlueprintCallable, Category = "RandomSpawn")
    //void ClearSpawnedPlatforms();
};
