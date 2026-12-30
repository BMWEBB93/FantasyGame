// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "WaveSettings.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FANTASYGAME_API FWaveSettings
{
	
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float WaveSpeed = .2f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)	
	float WaveFrequency = .0002f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float WaveAmplitude = 30.f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FVector2D WaveDirection = FVector2D(1.0f, .2f);

};
