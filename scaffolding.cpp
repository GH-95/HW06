#include "scaffolding.h"

Ascaffolding::Ascaffolding()
{
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	static ConstructorHelpers::FObjectFinder<UStaticMesh>MeshAsset(TEXT("/Game/Resources/Shapes/Shape_Cube.Shape_Cube"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterial>MaterialAsset(TEXT("/Game/Resources/Materials/M_CobbleStone_Smooth.M_CobbleStone_Smooth"));
	if (MaterialAsset.Succeeded())
	{
		StaticMeshComp->SetMaterial(0, MaterialAsset.Object);
	}
	RotationSpeed = 30.0f;
	MoveSpeed = 100.0f;
	MaxRange = 500.0f;
	Moving = true;
	Alpha = true;

	PrimaryActorTick.bCanEverTick = true;
}

void Ascaffolding::BeginPlay()
{
	Super::BeginPlay();

	SetActorLocation(FVector(0.0f, 0.0f, 100.0f));
	SetActorRotation(FRotator(0.0f, 0.0f, 0.0f));
	SetActorScale3D(FVector(2.0f));

	StartLocation = GetActorLocation();
}

void Ascaffolding::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!FMath::IsNearlyZero(RotationSpeed))
	{
		AddActorLocalRotation(FRotator(0.0f, RotationSpeed * DeltaTime, 0.0f));
	}

	if (Moving)
	{
		FVector CurrentLocation = GetActorLocation();
		float EndLocation = FVector::Dist(StartLocation, CurrentLocation);

		if (EndLocation >= MaxRange)
		{
			Alpha = !Alpha;
		}

		FVector MovementDirection = FVector(0.0f, 1.0f, 0.0f);

		if (!Alpha)
		{
			MovementDirection = -MovementDirection;
		}

		AddActorWorldOffset(MovementDirection * MoveSpeed * DeltaTime);
	}
}