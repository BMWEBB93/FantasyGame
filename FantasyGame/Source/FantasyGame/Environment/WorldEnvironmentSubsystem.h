// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WaveSettings.h"
#include "Subsystems/WorldSubsystem.h"

#include "Engine/DirectionalLight.h"
#include "EngineUtils.h"
#include "Materials/MaterialParameterCollection.h"


#include "WorldEnvironmentSubsystem.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class FANTASYGAME_API UWorldEnvironmentSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()
	
	public:
	
	// Returns the stat identifier used by Unreal Engine for profiling this tickable subsystem.
	virtual TStatId GetStatId() const override;

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
	// Time / Day
	
	void HandleTime(float DeltaTime);
	
	UFUNCTION(BlueprintImplementableEvent)
	void UpdateTime(const FString& Time);	
		
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Time / Day")
	float TimeRate = 1.f;
	
	UPROPERTY(VisibleAnywhere)
	float Seconds = 0.f;
	
	UPROPERTY(VisibleAnywhere)
	int Minutes = 0;
	
	UPROPERTY(VisibleAnywhere)
	int Hours = 0;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Time / Day")
	FString TimeString; 
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Time / Day")
	int Days = 0;
	
	
	// Day Night Cycle
	
	// Gets the sun directional light using tag
	void FindSun();
	
	// changes the angle of the sun depending on the time 
	void HandleDayNightCycle();

	
	UPROPERTY()
	ADirectionalLight* Sun;
	
	
	
	// Ocean Settings
	
	// Sets the wave settings for all waves 
	void UpdateOceanParameters();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ocean")
	TArray<FWaveSettings> WaveSettings;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ocean")
	TObjectPtr<UMaterialParameterCollection> OceanMPC;
	
	
};
