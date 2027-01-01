// Fill out your copyright notice in the Description page of Project Settings.


#include "BuoyancyComponent.h"

// Sets default values for this component's properties
UBuoyancyComponent::UBuoyancyComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UBuoyancyComponent::BeginPlay()
{
	Super::BeginPlay();

	// Get the world subsystem used for waves and time of day
	Environment = 
		GetWorld()->GetSubsystem<UWorldEnvironmentSubsystem>();

	// ...
	
}

// Called every frame
void UBuoyancyComponent::TickComponent(
	float DeltaTime,
	ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Get physics body
	UPrimitiveComponent* PhysicsBody =
		Cast<UPrimitiveComponent>(GetOwner()->GetRootComponent());


	const FVector Position = GetComponentLocation();

	// Get water height
	float WaterHeight = 0.f;

	if (Environment)
	{
		WaterHeight =
			Environment->GetWaterHeightAtLocation(Position);
	}
	

	// Calculate submersion
	const float Submersion =
		FMath::Clamp(
			(WaterHeight + PointDepth - Position.Z) / PointDepth,
			0.f,
			1.f
		);

	// Calculate buoyancy force
	const float Force = Submersion * BuoyancyStrength;

	// Apply force
	PhysicsBody->AddForceAtLocation(
		FVector(0.f, 0.f, Force),
		Position
	);

	// Debug output
	UE_LOG(LogTemp, Warning,
		TEXT("[%s] Position: %s | Water Height: %.2f | Submersion: %.2f | Force: %.2f"),
		*GetName(),
		*Position.ToString(),
		WaterHeight,
		Submersion,
		
		
		Force
	);
}