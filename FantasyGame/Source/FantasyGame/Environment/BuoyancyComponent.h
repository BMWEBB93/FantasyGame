// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "WorldEnvironmentSubsystem.h"

#include "BuoyancyComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FANTASYGAME_API UBuoyancyComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBuoyancyComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UWorldEnvironmentSubsystem* Environment;
	
	// The strength of the upwards buoyancy force
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Buoyancy")
	float BuoyancyStrength = 100000.f;

	// Force that counters movement in all directions
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Buoyancy")
	float Damping = 1000.f;

	// The depth in the water that maximum buoyancy force is applied
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Buoyancy")
	float PointDepth = 50.f;
};
