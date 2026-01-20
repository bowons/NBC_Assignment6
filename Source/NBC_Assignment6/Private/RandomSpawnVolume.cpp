// Fill out your copyright notice in the Description page of Project Settings.


#include "RandomSpawnVolume.h"
#include "RotatingPlatform.h"
#include "DisappearPlatform.h"
#include "Components/BoxComponent.h"

// Sets default values
ARandomSpawnVolume::ARandomSpawnVolume()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));

    // SpawnBox 컴포넌트 생성 및 설정
    SpawnBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnBox"));
    SpawnBox->SetupAttachment(RootComponent);
    SpawnBox->SetBoxExtent(FVector(1000.f, 1000.f, 50.f));
    SpawnBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SpawnBox->SetHiddenInGame(true);
}

// Called when the game starts or when spawned
void ARandomSpawnVolume::BeginPlay()
{
	Super::BeginPlay();
    
    SpawnRandomPuzzle();
}

FVector ARandomSpawnVolume::GetRandomLocationInVolume()
{
    if (!SpawnBox)
    {
        return GetActorLocation();
    }

    // 1) 박스 컴포넌트의 스케일된 Extent, 즉 x/y/z 방향으로 반지름 (절반 길이)을 구함
    // (200, 100, 50) (2, 1, 1) 스케일이라면 (400, 200, 100) 이 됨
    // 중심 -> 끝까지의 거리, 박스 컴포넌트의 실제 가로/세로/높이 절반 길이(Extent)를 반환
    FVector Origin = SpawnBox->GetComponentLocation();
    FVector BoxExtent = SpawnBox->GetScaledBoxExtent();

    // 박스 범위 내 랜덤 생성
    return Origin + FVector(
        FMath::FRandRange(-BoxExtent.X, BoxExtent.X),
        FMath::FRandRange(-BoxExtent.Y, BoxExtent.Y),
        FMath::FRandRange(-BoxExtent.Z, BoxExtent.Z)
    );
}

void ARandomSpawnVolume::SpawnRandomRotatingPlatforms()
{
    if (!RotatingPlatformClass)
    {
        return;
    }

    for (int32 i = 0; i < NumRotatingPlatforms; i++)
    {
        FVector SpawnLocation = GetRandomLocationInVolume();
        FRotator SpawnRotation = FRotator::ZeroRotator;

        // 엑터 스폰
        FActorSpawnParameters SpawnParams;
        // 폰 위치에 다른 오브젝트가 있으면, 충돌하지 않는 가까운 위치로 자동 이동 시도 / 위치 조정이 불가능해도 무조건 스폰됨
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

        ARotatingPlatform* Platform = GetWorld()->SpawnActor<ARotatingPlatform>(
            RotatingPlatformClass,
            SpawnLocation,
            SpawnRotation,
            SpawnParams
        );

        if (Platform)
        {
            SpawnedPlatforms.Add(Platform);

            // 랜덤 속성 부여 설정
            float RandomSpeed = FMath::FRandRange(RotationSpeedRange.X, RotationSpeedRange.Y);

            Platform->SetRotationSpeed(RandomSpeed);
            //Platform->SetRotationAxis(FRotator(0, 1, 0)); // Yaw 회전
        }
    }

}

void ARandomSpawnVolume::SpawnRandomDisappearPlatforms()
{
    if (!DisappearPlatformClass)
    {
        return;
    }

    for (int32 i = 0; i < NumDisappearPlatforms; i++)
    {
        FVector SpawnLocation = GetRandomLocationInVolume();
        FRotator SpawnRotation = FRotator::ZeroRotator;

        // 엑터 스폰
        FActorSpawnParameters SpawnParams;
        // 폰 위치에 다른 오브젝트가 있으면, 충돌하지 않는 가까운 위치로 자동 이동 시도 / 위치 조정이 불가능해도 무조건 스폰됨
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

        ADisappearPlatform* Platform = GetWorld()->SpawnActor<ADisappearPlatform>(
            DisappearPlatformClass,
            SpawnLocation,
            SpawnRotation,
            SpawnParams
        );

        if (Platform)
        {
            SpawnedPlatforms.Add(Platform);

            float RandomDisappearDelay = FMath::FRandRange(DisappearDelayRange.X, DisappearDelayRange.Y);
            float RandomReappearDelay = FMath::FRandRange(ReappearDelayRange.X, ReappearDelayRange.Y);

            Platform->SetDisappearDelay(RandomDisappearDelay);
            Platform->SetReappearDelay(RandomReappearDelay);
        }
    }
}

void ARandomSpawnVolume::SpawnRandomPuzzle()
{
    SpawnRandomRotatingPlatforms();
    SpawnRandomDisappearPlatforms();

}
