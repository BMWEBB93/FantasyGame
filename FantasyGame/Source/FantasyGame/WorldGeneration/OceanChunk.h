// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProceduralMeshComponent.h"

#include "OceanChunk.generated.h"

UCLASS()
class FANTASYGAME_API AOceanChunk : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AOceanChunk();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to create the ocean chunk
	UFUNCTION()
	void GenerateChunk(UMaterialInterface* OceanMaterial);
	
	// The mesh of the chunk
	UPROPERTY()
	UProceduralMeshComponent* Mesh;
	

	
	// The world coordinate of the chunk, 0,0 is the spawn point of the player
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameters")
	FIntPoint WorldCoord = FIntPoint(0, 0);

	// the position of the chunk relative to the player, 0, 0 is players current chunk
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameters")
	FIntPoint ChunkCoord = FIntPoint(0, 0);
	
	
	
	// The height the ocean is spawned at
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Parameters")
	float OceanLevel = 0.f;
	
	// The distance between the vetices of the ocean mesh
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Parameters")
	float Scale = 150;
	
	// The UV scale of the ocean mesh
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Parameters")
	float UVScale = 150;

	// The amount of vertices along one side of the ocean mesh 
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Parameters")
	int Resolution = 64;
	
	// The LOD of the chunk
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Parameters")
	int LOD = 1;
};
