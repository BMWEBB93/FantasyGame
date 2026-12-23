// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PieceType.h"
#include "BuildingSize.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"

#include "BuildingCreator.generated.h"

/**
 * Generates procedural buildings using modular static mesh pieces.
 * Buildings are constructed from foundations, floors, walls, stairs and roofs.
 * Hierarchical Instanced Static Mesh Components are used to efficiently render
 * multiple instances of the same mesh.
 */
UCLASS()
class FANTASYGAME_API ABuildingCreator : public AActor
{
    GENERATED_BODY()

public:

    // Sets default values for this actor and initialises its root component.
    ABuildingCreator();

protected:

    // Called when the game starts or when the actor enters the world.
    virtual void BeginPlay() override;

public:

    /**
     * Generates the foundation of the building.
     * Places the appropriate wall and stair pieces around the building footprint.
     *
     * @param WallHISM HISM component used to place standard wall pieces.
     * @param Wall2SideHISM HISM component used for walls with two exposed sides.
     * @param WallUHISM HISM component used for U-shaped wall pieces.
     * @param WallCornerHISM HISM component used for corner wall pieces.
     * @param StairsHISM HISM component used to place stairs.
     * @param StartLocation World position where the foundation generation begins.
     */
    void CreateFoundation(
        UHierarchicalInstancedStaticMeshComponent** WallHISM,
        UHierarchicalInstancedStaticMeshComponent** Wall2SideHISM,
        UHierarchicalInstancedStaticMeshComponent** WallUHISM,
        UHierarchicalInstancedStaticMeshComponent** WallCornerHISM,
        UHierarchicalInstancedStaticMeshComponent** StairsHISM,
        FVector StartLocation);

    /**
     * Generates an individual floor of the building.
     * Places floor, wall, corner and door pieces according to the building layout.
     *
     * @param WallHISM HISM component used for standard wall pieces.
     * @param WallCornerHISM HISM component used for corner wall pieces.
     * @param FloorHISM HISM component used to place floor pieces.
     * @param WallDoorHISM HISM component used for walls containing door openings.
     * @param IntDoorHISM HISM component used for interior door pieces.
     * @param FloorNumber Index of the floor currently being generated.
     * @param StartLocation World position where this floor begins.
     */
    void CreateFloor(
        UHierarchicalInstancedStaticMeshComponent** WallHISM,
        UHierarchicalInstancedStaticMeshComponent** WallCornerHISM,
        UHierarchicalInstancedStaticMeshComponent** FloorHISM,
        UHierarchicalInstancedStaticMeshComponent** HalfFloorHISM,
        UHierarchicalInstancedStaticMeshComponent** WallDoorHISM,
        UHierarchicalInstancedStaticMeshComponent** WallWindowHISM,
        UHierarchicalInstancedStaticMeshComponent** WindowHISM,
        UHierarchicalInstancedStaticMeshComponent** DoorFrameHISM,
        UHierarchicalInstancedStaticMeshComponent** StairsHISM,
        UHierarchicalInstancedStaticMeshComponent** OverhangHISM,
        UHierarchicalInstancedStaticMeshComponent** OverhangCornerHISM,
        UHierarchicalInstancedStaticMeshComponent** OverhangCornerTopHISM,  
        UHierarchicalInstancedStaticMeshComponent** OverhangEndLHISM,
        UHierarchicalInstancedStaticMeshComponent** OverhangEndRHISM,
        UHierarchicalInstancedStaticMeshComponent** OverhangRoofHISM,
        UHierarchicalInstancedStaticMeshComponent** IntDoorHISM,
        int FloorNumber,
        FVector StartLocation);

    /**
     * Generates the roof of the building using the appropriate roof meshes.
     *
     * @param RoofHISM HISM component used to place roof pieces.
     * @param RoofWallHISM HISM component used to place roof wall pieces.
     * @param StartLocation World position where the roof generation begins.
     */
    void CreateRoof(
        UHierarchicalInstancedStaticMeshComponent** RoofHISM,
        UHierarchicalInstancedStaticMeshComponent** RoofWallHISM,
        FVector StartLocation);

    // Updates the building's X and Y dimensions based on the selected building size.
    void SetBuildingDimensions();

    // Generates the complete building using the selected dimensions, meshes and floor count.
    // Can be called from the Unreal Editor through the Details panel.
    UFUNCTION(BlueprintCallable, CallInEditor, Category = "Building Creator")
    void CreateBuilding();

    // Removes the previously generated building instances and components.
    // Can be called from the Unreal Editor through the Details panel.
    UFUNCTION(BlueprintCallable, CallInEditor, Category = "Building Creator")
    void ClearBuilding();

    // Stores the HISM components used to render each type of building piece.
    // The EPieceType key identifies which type of mesh each component represents.
    UPROPERTY()
    TMap<EPieceType, UHierarchicalInstancedStaticMeshComponent*> HISMs;

    // Collection of static meshes used to construct the different building pieces.
    // Each mesh is associated with a piece type.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building Creator")
    TMap<EPieceType, UStaticMesh*> Meshes;

    // Stores the roof meshes available for each supported building size.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building Creator")
    TMap<EBuildingSize, UStaticMesh*> Roofs;

    // Stores the roof wall meshes available for each supported building size.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building Creator")
    TMap<EBuildingSize, UStaticMesh*> RoofWalls;

    // Width and depth of an individual modular building piece, in centimetres.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building Creator")
    float PieceSize = 200.f;

    // Height of an individual wall or building piece, in centimetres.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building Creator")
    float PieceHeight = 312.f;

    // Height of the foundation, in centimetres.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building Creator")
    float FoundationHeight = 100.f;

    // Determines the overall footprint of the building.
    // The selected enum value is converted into X and Y dimensions.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building Creator")
    EBuildingSize BuildingSize = EBuildingSize::R2x4;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building Creator")
    FIntPoint WindowsPerSide = FIntPoint(0, 0);
    
   
    
    // Stores the calculated width and depth of the building in modular pieces.
    // This is updated by SetBuildingDimensions().
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Building Creator")
    FIntPoint BuildingDimensions = FIntPoint(2, 4);

    // Number of floors to generate above the foundation.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building Creator")
    int FloorCount = 1;
};
