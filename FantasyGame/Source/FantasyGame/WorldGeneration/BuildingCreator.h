// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PieceType.h"
#include "BuildingSize.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"

#include "BuildingCreator.generated.h"

UCLASS()
class FANTASYGAME_API ABuildingCreator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABuildingCreator();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	
	void CreateFoundation(
		UHierarchicalInstancedStaticMeshComponent** WallHISM,
		UHierarchicalInstancedStaticMeshComponent** Wall2SideHISM,
		UHierarchicalInstancedStaticMeshComponent** WallUHISM,
		UHierarchicalInstancedStaticMeshComponent** WallCornerHISM, 
		UHierarchicalInstancedStaticMeshComponent** StairsHISM, 
	    FVector StartLocation);
	
	
	void CreateFloor(
	UHierarchicalInstancedStaticMeshComponent** WallHISM,
	UHierarchicalInstancedStaticMeshComponent** WallCornerHISM,
	UHierarchicalInstancedStaticMeshComponent** FloorHISM,
	UHierarchicalInstancedStaticMeshComponent** WallDoorHISM,
	UHierarchicalInstancedStaticMeshComponent** IntDoorHISM,
	int FloorNumber,
	FVector StartLocation);

	void CreateRoof(
	UHierarchicalInstancedStaticMeshComponent** RoofHISM,
	UHierarchicalInstancedStaticMeshComponent** RoofWallHISM,
	FVector StartLocation);
	
	void SetBuildingDimensions();
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "Builing Creator")
	void CreateBuilding();	
	
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "Builing Creator")
	void ClearBuilding();	
	

	
	UPROPERTY()
	TMap<EPieceType,UHierarchicalInstancedStaticMeshComponent*> HISMs;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite , Category = "Builing Creator")
	TMap<EPieceType,UStaticMesh*> Meshes;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite , Category = "Builing Creator")
	TMap<EBuildingSize, UStaticMesh*> Roofs;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite , Category = "Builing Creator")
	TMap<EBuildingSize, UStaticMesh*> RoofWalls;
	

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Builing Creator")
	float PieceSize = 200.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Builing Creator")
	float PieceHeight = 312.f;
		
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Builing Creator")
	float FoundationHeight = 100.f;
	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Builing Creator")
	EBuildingSize BuildingSize = EBuildingSize::R2x4;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Builing Creator")
	FIntPoint BuildingDimensions = FIntPoint( 2,4);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Builing Creator")
	int FloorCount = 1;
};
