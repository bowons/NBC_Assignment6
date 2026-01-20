// Fill out your copyright notice in the Description page of Project Settings.


#include "DisappearPlatform.h"
#include "GameFramework/Character.h"

// Sets default values
ADisappearPlatform::ADisappearPlatform()
{
    // Scene Component 생성하고 Root 설정
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    RootComponent = SceneRoot;

    // Static Mesh Component 생성하고 SceneRoot에 Attach
    PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
    PlatformMesh->SetupAttachment(SceneRoot);

    PlatformMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    PlatformMesh->SetCollisionObjectType(ECollisionChannel::ECC_WorldStatic);
    PlatformMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);

    PlatformMesh->SetNotifyRigidBodyCollision(true);

    PrimaryActorTick.bCanEverTick = false;
}

void ADisappearPlatform::BeginPlay()
{
	Super::BeginPlay();

    PlatformMesh->OnComponentHit.AddDynamic(this, &ADisappearPlatform::OnPlatformHit);
}

void ADisappearPlatform::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);

    // 타이머 정리
    GetWorld()->GetTimerManager().ClearTimer(DisappearTimerHandle);
    GetWorld()->GetTimerManager().ClearTimer(ReappearTimerHandle);
}

void ADisappearPlatform::StartDisappear()
{
    GetWorld()->GetTimerManager().SetTimer(
        DisappearTimerHandle,
        this,
        &ADisappearPlatform::DisappearPlatform,
        DisappearDelay,
        false
    );
}

void ADisappearPlatform::ReappearPlatform()
{
    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
    bIsVisible = true;
}

void ADisappearPlatform::DisappearPlatform()
{
    SetActorHiddenInGame(true);
    SetActorEnableCollision(false);
    bIsVisible = false;

    GetWorld()->GetTimerManager().SetTimer(
        ReappearTimerHandle,
        this,
        &ADisappearPlatform::ReappearPlatform,
        ReappearDelay,
        false
    );
}

void ADisappearPlatform::OnPlatformHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    if (!bIsVisible)
    {
        return;
    }

    ACharacter* Character = Cast<ACharacter>(OtherActor);
    if (Character && !GetWorld()->GetTimerManager().IsTimerActive(DisappearTimerHandle))
    {
        StartDisappear();
    }
}

