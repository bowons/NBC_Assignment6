// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingPlatform.h"

// Sets default values
AMovingPlatform::AMovingPlatform()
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
void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	
    // 초기 위치를 Begin Play 시에 저장
    StartLocation = GetActorLocation();
}

// Called every frame
void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    MovingPlatform(DeltaTime);
}

void AMovingPlatform::MovingPlatform(float DeltaTime)
{
    if (MoveSpeed == 0.f)
    {
        return;
    }

    // 현재 위치 받기
    FVector CurrentLocation = GetActorLocation();

    // StartLocation과의 거리를 측정해둔다.
    FVector StartToCurrent = CurrentLocation - StartLocation;
    float DistanceFromStart = FVector::DotProduct(StartToCurrent, MoveAxis.GetSafeNormal());
    /*
        위 코드 설명 
        A(Current) - B(Start) 하면 Start -> Current 방향의 벡터가 나온다 A - B : B->A
        DotProduct(행렬 곱)는 내적의 결과 값과도 같다. (A dot B = |A||B|cos theta)
        내적 - 관심 있는 방향으로 얼마나 이동했는지 -> 한 벡터가 다른 한 벡터의 방향으로 얼마나 뻗어있는지?

        DotProduct((300, 100, 0), (1, 0, 0))
        = 300*1 + 100*0 + 0*0
        = 300
        
    */
    // 이동 범위 벗어났으면 방향을 역방향으로 전환
    if (DistanceFromStart >= MaxRange)
    {
        CurrentDirection = -1;
    }
    else if (DistanceFromStart <= 0.0f)  // StartLocation 도달
    {
        CurrentDirection = 1;
    }

    float MovementAmount = MoveSpeed * DeltaTime * CurrentDirection;
    FVector MovementDelta = MoveAxis.GetSafeNormal() * MovementAmount;

    SetActorLocation(CurrentLocation + MovementDelta);
}

