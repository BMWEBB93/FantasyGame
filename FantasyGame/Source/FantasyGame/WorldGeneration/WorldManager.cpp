// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldManager.h"

// Sets default values
AWorldManager::AWorldManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// Create the world generator
	WorldGenerator = new FWorldGenerator();

}

// Called when the game starts or when spawned
void AWorldManager::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWorldManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to create the world
void AWorldManager::GenerateWorld()
{
	ClearWorld();
	
	// calculate the chunk size
	ChunkSize = ChunkResolution * ChunkScale;
	
	// Create noise offset from world seed
	FRandomStream SeedStream(Seed);
	SeedOffsetX = SeedStream.FRandRange(-100000.f, 100000.f);
	SeedOffsetY = SeedStream.FRandRange(-100000.f, 100000.f);
	
	
	// Get amount of loaded chunks along one axis
	int TotalLoadedChunksSize = (
		(LOD1RenderDistance + LOD2RenderDistance + LOD3RenderDistance + LOD4RenderDistance + LOD5RenderDistance)
		* 2)
		+ 1;
	
	// Spawn loaded Chunks around the player 
	for (int y = 0; y < TotalLoadedChunksSize; y++)
	{
		for (int x = 0; x < TotalLoadedChunksSize; x++)
		{
			// get the coordinate of the chunk relative to the player
			FIntPoint Coord = FIntPoint(x - TotalLoadedChunksSize / 2, y - TotalLoadedChunksSize / 2);
			
			// Get the spawn location of the chunk
			FVector SpawnLocation(
		   Coord.X * ChunkSize,
		   Coord.Y * ChunkSize,
		   0.0f);
			
			// Spawn the chunk
			AChunkVisualiser* Chunk = 
			GetWorld()->SpawnActor<AChunkVisualiser>(
				AChunkVisualiser::StaticClass(),
				SpawnLocation,
				FRotator::ZeroRotator
			);
			
			// Find LOD of chunk
			Chunk->LOD = GetLOD(Coord);
			
			// Set chunk variables
			Chunk->Resolution = ChunkResolution;
			Chunk->Scale = ChunkScale;
			Chunk->ChunkUVScale = ChunkUVScale;			
			Chunk->WorldCoord = Coord;
			Chunk->ChunkCoord = Coord;
			
			Chunk->OceanDepth = OceanDepth;
			
			Chunk->SetFolderPath(FName("Chunks/Land"));

			// add chunk to map
			ChunkVisualisers.Add(FIntPoint(x, y), Chunk);		
			
			// get the direction of any LOD transitions
			FIntPoint LODBoundary = GetLODTransitionBoundary(Chunk->LOD, Coord);	
			Chunk->LODBoundary = LODBoundary;		
			
			// Generate mesh with terrain data
			Chunk->GenerateChunk( TerrainMaterial, LODBoundary, 0);			
		}
	}
	
	
	// Generate Ocean
	for (int y = 0; y < TotalLoadedChunksSize; y++)
	{
		for (int x = 0; x < TotalLoadedChunksSize; x++)
		{
			// get the coordinate of the chunk relative to the player
			FIntPoint Coord = FIntPoint(x - TotalLoadedChunksSize / 2, y - TotalLoadedChunksSize / 2);
			
			// Get the spawn location of the chunk
			FVector SpawnLocation(
		   Coord.X * ChunkSize,
		   Coord.Y * ChunkSize,
		   0.0f);
			
			// Spawn the chunk
			AOceanChunk* OceanChunk = 
				GetWorld()->SpawnActor<AOceanChunk>(
					AOceanChunk::StaticClass(),
					SpawnLocation,
					FRotator::ZeroRotator
				);
			
			// Set chunk variables
			OceanChunk->LOD = GetLOD(Coord);
			OceanChunk->WorldCoord = Coord;
			OceanChunk->ChunkCoord = Coord;
			
			OceanChunk->Resolution = ChunkResolution;
			OceanChunk->Scale = ChunkScale;
			OceanChunk->UVScale = ChunkUVScale;
			
			OceanChunk->SetFolderPath(FName("Chunks/Ocean"));

			
			// add chunk to map
			OceanChunks.Add(FIntPoint(x, y), OceanChunk);

			// Generate ocean chunk mesh
			OceanChunk->GenerateChunk(OceanMaterial);
		}
	}	
}

// Called to clear the currently created world
void AWorldManager::ClearWorld()
{
	// Loop through chunks and delete each one 
	for (auto& Pair : ChunkVisualisers)
	{
		if (IsValid(Pair.Value))
		{
			Pair.Value->Destroy();
		}
	}
	ChunkVisualisers.Empty(); // Clear Map
	
	// Loop through ocean chunks and delete each one 
	for (auto& Pair : OceanChunks)
	{
		if (IsValid(Pair.Value))
		{
			Pair.Value->Destroy();
		}
	}
	OceanChunks.Empty(); // clear map
	
	ChunkData.Empty(); // Clear the map of terrain data
}

// Used to determine the LOD of a chunk based on its chunk position
int AWorldManager::GetLOD(FIntPoint Coord)
{
	int LOD = 1;
	if (FMath::Abs(Coord.X) > LOD1RenderDistance || FMath::Abs(Coord.Y) > LOD1RenderDistance)
	{
		LOD = 2;
	}
			
	if (FMath::Abs(Coord.X) > LOD1RenderDistance + LOD2RenderDistance ||
		FMath::Abs(Coord.Y) > LOD1RenderDistance + LOD2RenderDistance)
	{
		LOD = 3;
	}

	if (FMath::Abs(Coord.X) > LOD1RenderDistance + LOD2RenderDistance + LOD3RenderDistance || 
		FMath::Abs(Coord.Y) > LOD1RenderDistance + LOD2RenderDistance + LOD3RenderDistance)
	{
		LOD = 4;
	}
	
	if (FMath::Abs(Coord.X) > LOD1RenderDistance + LOD2RenderDistance + LOD3RenderDistance + LOD4RenderDistance || 
	FMath::Abs(Coord.Y) > LOD1RenderDistance + LOD2RenderDistance + LOD3RenderDistance + LOD4RenderDistance)
	{
		LOD = 5;
	}
	return LOD;
}

// Used to determine whether chunk borders chunks at a different LOD
FIntPoint AWorldManager::GetLODTransitionBoundary(int LOD, FIntPoint Coord)
{
	int CurrentLODMaxDistance = 0;
	FIntPoint LODBoundary = FIntPoint(0, 0);

	if (LOD == 5) return LODBoundary; // LOD 5 doesnt need stitching

	// Get the distance required for chunk to be on edge of lod
	switch (LOD)
	{
	case 1: CurrentLODMaxDistance = LOD1RenderDistance;
		break;

	case 2: CurrentLODMaxDistance = LOD1RenderDistance + LOD2RenderDistance;
		break;

	case 3: CurrentLODMaxDistance = LOD1RenderDistance + LOD2RenderDistance + LOD3RenderDistance;
		break;
		
	case 4: CurrentLODMaxDistance = LOD1RenderDistance + LOD2RenderDistance + LOD3RenderDistance + LOD4RenderDistance;
		break;
	}

	// check chunk is on the edge
	if (Coord.X ==  CurrentLODMaxDistance) LODBoundary.X =  1;
	if (Coord.X == -CurrentLODMaxDistance) LODBoundary.X = -1;

	if (Coord.Y ==  CurrentLODMaxDistance) LODBoundary.Y =  1;
	if (Coord.Y == -CurrentLODMaxDistance) LODBoundary.Y = -1;	

	return LODBoundary;
}

