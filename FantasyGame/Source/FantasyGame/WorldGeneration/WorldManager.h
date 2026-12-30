// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WorldGenerator.h"
#include "ChunkVisualiser.h"
#include "OceanChunk.h"
#include "ChunkData.h"

#include "WorldManager.generated.h"

UCLASS()
class FANTASYGAME_API AWorldManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWorldManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	
	// Creates the data and spawns the chunks to represent the data
	UFUNCTION(CallInEditor,BlueprintCallable, Category = "Generation")
	void GenerateWorld();
	
	// Deletes the spawned chunks and clears the terrain data
	UFUNCTION(CallInEditor,BlueprintCallable, Category = "Generation")
	void ClearWorld();
	
	
	
	
	
	
	
	
	//////////////////////////////////////
	// Chunk Management 
	//////////////////////////////////////
	
	// Used to find what LOD a chunk should spawn with, calculated using chunk coordinate from the player
	int GetLOD(FIntPoint Coord);
	
	// Check whether the chunk is bordering chunks at a different LOD
	FIntPoint GetLODTransitionBoundary(int LOD, FIntPoint Coord);

	
	// Chunks that represent ocean at a location
	UPROPERTY()
	TMap<FIntPoint, AOceanChunk*> OceanChunks;
	
	// Visually represents the data on a specific chunk
	UPROPERTY()
	TMap<FIntPoint, AChunkVisualiser*> ChunkVisualisers;
	
	// The terrain data of the chunks in the world
	UPROPERTY()
	TMap<FIntPoint, FChunkData> ChunkData;
	
	// build queues for land chunks
	UPROPERTY()
	TArray<AChunkVisualiser*> PendingChunkRebuilds;
	
	// build queues for ocean chunks
	UPROPERTY()
	TArray<AOceanChunk*> PendingOceanRebuilds;
	
	
	//////////////////////////////////////
	// World Generation 
	//////////////////////////////////////
	
	// World Generator class used to create world data
	FWorldGenerator* WorldGenerator;	
	
	
	// Unique seed that determines terrain that gets spawned.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation")
	int Seed = 12345;
	
	// Offsets the noise in the x direction, calculated from seed 
	UPROPERTY()
	float SeedOffsetX;
	
	// Offsets the noise in the y direction, calculated from seed 
	UPROPERTY()
	float SeedOffsetY;
	
	
	// Ocean Settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Settings - Ocean")
	float OceanDepth = 1000.f;	
	
	
	//////////////////////////////////////
	// Player References 
	//////////////////////////////////////
	
	// player reference used to move chunks
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACharacter* Player;

	// The Player chunk coordinate in the previous frame
	UPROPERTY()
	FIntPoint LastPlayerCoord = FIntPoint(0, 0);

	// The player chunk coordinate in this frame
	UPROPERTY()
	FIntPoint PlayerChunkCoord = FIntPoint(0, 0);
	
	
	
	//////////////////////////////////////
	// Chunk Settings
	//////////////////////////////////////
	
	// Size of a chunk along one axis, calculated from scale*resolution
	UPROPERTY()
	float ChunkSize;
	
	// Value that represents how many shifts and direction that chunks should move
	UPROPERTY()
	FIntPoint ShiftsToMake = FIntPoint(0,0 );
	
	// Auto material for every land chunk
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation - Chunk Settings")
	UMaterialInterface* TerrainMaterial;
	
	// Auto material for every ocean chunk
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation - Chunk Settings")
	UMaterialInterface* OceanMaterial;

	// Represents the distance between vertices in a chunk mesh
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation - Chunk Settings")
	float ChunkScale = 150;

	// Represents the amount of vertices along one edge of a chunk mesh
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation - Chunk Settings")
	int ChunkResolution = 64;

	// the UV scale of a chunk mesh
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation - Chunk Settings")
	float ChunkUVScale = 150;
	
	
	
	//////////////////////////////////////
	// LOD Settings
	//////////////////////////////////////	
	/**
	 * The terrain is rendered using five different Levels of Detail (LOD).
	 * Higher LOD levels use lower mesh resolutions to reduce rendering cost
	 * for chunks further away from the player.
	 *
	 * Each setting defines the maximum chunk distance at which that LOD
	 * level is used. Distances are measured in chunks.
	 */	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation - LOD Settings")
	int LOD1RenderDistance = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation - LOD Settings")
	int LOD2RenderDistance = 2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation - LOD Settings")
	int LOD3RenderDistance = 2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation - LOD Settings")
	int LOD4RenderDistance = 2;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation - LOD Settings")
	int LOD5RenderDistance = 10;
};
