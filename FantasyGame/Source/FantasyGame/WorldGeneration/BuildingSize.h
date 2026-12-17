// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BuildingSize.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EBuildingSize : uint8
{
	R2x2Tower UMETA(DisplayName = "R2x2Tower"),
	R1x2 UMETA(DisplayName = "R1x2"),
	R2x2 UMETA(DisplayName = "R2x2"),
	R2x3 UMETA(DisplayName = "R2x3"),
	R2x4 UMETA(DisplayName = "R2x4"),
	R3x4 UMETA(DisplayName = "R3x4"),
	R3x5 UMETA(DisplayName = "R3x5"),
	R3x6 UMETA(DisplayName = "R3x6"),
	R3x7 UMETA(DisplayName = "R3x7"),
	R4x4 UMETA(DisplayName = "R4x4"),
	R4x5 UMETA(DisplayName = "R4x5"),
	R4x6 UMETA(DisplayName = "R4x6"),
	R4x7 UMETA(DisplayName = "R4x7"),
	


};
