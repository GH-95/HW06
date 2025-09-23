#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "scaffolding.generated.h"

UCLASS()
class HW06_API Ascaffolding : public AActor
{
	GENERATED_BODY()
	
public:	
	Ascaffolding();

protected:
	USceneComponent* SceneRoot;
	UStaticMeshComponent* StaticMeshComp;

	UPROPERTY(EditAnywhere, Category = "Movement");
	float RotationSpeed;
	UPROPERTY(EditAnywhere, Category = "Movement");
	float MoveSpeed;
	UPROPERTY(EditAnywhere, Category = "Movement");
	float MaxRange;
	UPROPERTY(EditAnywhere, Category = "Movement");
	bool Moving;

	FVector StartLocation;
	bool Alpha;
	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
