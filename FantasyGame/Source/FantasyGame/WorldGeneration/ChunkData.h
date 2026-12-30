// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LocationType.h"

#include "ChunkData.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FANTASYGAME_API FChunkData
{
	GENERATED_BODY()
	
	UPROPERTY()
	ELocationType Location = ELocationType::NONE;
	
	
	UPROPERTY()
	TArray<float> Heights; // Heightmap 
	
	// chunk coordinate in the world that the data represents
	UPROPERTY(EditAnywhere)
	FIntPoint WorldCoord = FIntPoint(0, 0);
};
