// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PieceType.generated.h"
/**
 * 
 */
UENUM(BlueprintType)
enum class EPieceType : uint8
{
	NONE UMETA(DisplayName = "NONE"),
	Foundation UMETA(DisplayName = "Foundation"),
	Foundation2Side UMETA(DisplayName = "Foundation2Side"),
	FoundationU UMETA(DisplayName = "FoundationU"),
	FoundationCorner UMETA(DisplayName = "FoundationCorner"),
	FoundationStairs UMETA(DisplayName = "FoundationStairs"),
	Balcony UMETA(DisplayName = "Balcony"),
	BalconyCorner UMETA(DisplayName = "BalconyCorner"),
	GroundWall UMETA(DisplayName = "GroundWall"),
	Wall UMETA(DisplayName = "Wall"),
	GroundCorner UMETA(DisplayName = "GroundCorner"),
	GroundWallDoor UMETA(DisplayName = "GroundWallDoor"),
	GroundDoorFrame UMETA(DisplayName = "GroundDoorFrame"),
	WindowFrame UMETA(DisplayName = "WindowFrame"),
	GroundWindowFrame UMETA(DisplayName = "GroundWindowFrame"),
	InteriorDoor UMETA(DisplayName = "InteriorDoor"),
	GroundWallWindow UMETA(DisplayName = "GroundWallWindow"),
	WallWindow UMETA(DisplayName = "WallWindow"),
	GroundFloor UMETA(DisplayName = "GroundFloor"),
	Floor UMETA(DisplayName = "Floor"),
	HalfFloor UMETA(DisplayName = "HalfFloor"),
	OverHang UMETA(DisplayName = "OverHang"),
	OverHangCorner UMETA(DisplayName = "OverHangCorner"),
	OverHangCornerTop UMETA(DisplayName = "OverHangCornerTop"),
	OverHangEndL UMETA(DisplayName = "OverHangEndL"),
	OverHangEndR UMETA(DisplayName = "OverHangEndR"),
	OverHangRoof UMETA(DisplayName = "OverHangRoof"),
	Roof UMETA(DisplayName = "Roof"),
	RoofWall UMETA(DisplayName = "RoofWall"),
	Stairs UMETA(DisplayName = "Stairs"),

};
