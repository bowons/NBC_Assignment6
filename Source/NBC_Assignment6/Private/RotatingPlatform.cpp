// Fill out your copyright notice in the Description page of Project Settings.


#include "RotatingPlatform.h"

// Sets default values
ARotatingPlatform::ARotatingPlatform()
{
    // Scene Component 생성하고 Root 설정
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    RootComponent = SceneRoot;

    // Static Mesh Component 생성하고 SceneRoot에 Attach
    PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
    PlatformMesh->SetupAttachment(SceneRoot);

    PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ARotatingPlatform::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARotatingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    RotatingPlatform(DeltaTime);
}

void ARotatingPlatform::RotatingPlatform(float DeltaTime)
{
    if (RotationSpeed != 0.f)
    {
        float RotationAmount = RotationSpeed * DeltaTime;
        AddActorLocalRotation(RotationAxis * RotationAmount);
    }
}



