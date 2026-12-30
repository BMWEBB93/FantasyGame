// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class  ELocationType : uint8
{
	NONE UMETA(DisplayName = "NONE"),
	Ocean UMETA(DisplayName = "Ocean"),
	TemperateForest UMETA(DisplayName = "TemperateForest"),
	BirchForest UMETA(DisplayName = "BirchForest"),
	PineForest UMETA(DisplayName = "PineForest"),
	Marsh UMETA(DisplayName = "Marsh"),
	Mountain UMETA(DisplayName = "Mountain"),
	MountainTop UMETA(DisplayName = "MountainTop")
};
