// Fill out your copyright notice in the Description page of Project Settings.


#include "BuildingCreator.h"

#include "Misc/MapErrors.h"

// Sets default values
ABuildingCreator::ABuildingCreator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

}

// Called when the game starts or when spawned
void ABuildingCreator::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABuildingCreator::CreateFoundation(
	UHierarchicalInstancedStaticMeshComponent** WallHISM,
	UHierarchicalInstancedStaticMeshComponent** Wall2SideHISM,
	UHierarchicalInstancedStaticMeshComponent** WallUHISM,
	UHierarchicalInstancedStaticMeshComponent** WallCornerHISM, 
	UHierarchicalInstancedStaticMeshComponent** StairsHISM, 
	FVector StartLocation)
{	
	int MaxX = BuildingDimensions.X - 1;
	int MaxY = BuildingDimensions.Y - 1;
	
	
	FTransform StairTransform;
	StairTransform.SetLocation(StartLocation +
		FVector(PieceSize* (BuildingDimensions.X/2) , - PieceSize, 0));
	StairTransform.SetRotation(FRotator(0, 180, 0).Quaternion());

	(*StairsHISM)->AddInstance(StairTransform);

	
	for (int x = 0; x < BuildingDimensions.X; x++)
	{
		for (int y = 0; y < BuildingDimensions.Y; y++)
		{
			FVector Location = StartLocation + FVector(x * PieceSize, y * PieceSize, 0);
			
			FTransform Transform;
			Transform.SetLocation(Location);					
			
			// bottom left corner
			if (x == 0 && y == 0)
			{
				if (BuildingDimensions.X == 1)
				{
					(*WallUHISM)->AddInstance(Transform);
				}
				else
				{
					Transform.SetRotation(FRotator(0, 270, 0).Quaternion());
					(*WallCornerHISM)->AddInstance(Transform);				
				}
				
			}
			// top left corner
			else if (x == MaxX && y == 0)
			{				
				(*WallCornerHISM)->AddInstance(Transform);
			}	
			// bottom right corner
			else if (x == 0 && y == MaxY)
			{
				Transform.SetRotation(FRotator(0, 180, 0).Quaternion());
				if (BuildingDimensions.X == 1)
				{
					(*WallUHISM)->AddInstance(Transform);
				}
				else
				{
					(*WallCornerHISM)->AddInstance(Transform);	
				}
					
				
			}
			// top right corner
			else if (x == MaxX && y == MaxY)
			{
				Transform.SetRotation(FRotator(0, 90, 0).Quaternion());
				(*WallCornerHISM)->AddInstance(Transform);
			}
			
			// bottom wall
			else if (x == 0)
			{
				if (BuildingDimensions.X == 1)
				{
					(*Wall2SideHISM)->AddInstance(Transform);
				}
				else
				{
					(*WallHISM)->AddInstance(Transform);
				}
				
			}
			// left wall
			else if (y == 0) 
			{
				Transform.SetRotation(FRotator(0, 90, 0).Quaternion());
				(*WallHISM)->AddInstance(Transform);
			}
			// top wall
			else if (x == MaxX)
			{
				Transform.SetRotation(FRotator(0, 180, 0).Quaternion());
				(*WallHISM)->AddInstance(Transform);
			}
			// right wall
			else if (y == MaxY)
			{
				Transform.SetRotation(FRotator(0, 270, 0).Quaternion());
				(*WallHISM)->AddInstance(Transform);
			}		
		}
	}
}


void ABuildingCreator::CreateFloor(UHierarchicalInstancedStaticMeshComponent** WallHISM,
	UHierarchicalInstancedStaticMeshComponent** WallCornerHISM,
	UHierarchicalInstancedStaticMeshComponent** FloorHISM,
	UHierarchicalInstancedStaticMeshComponent** WallDoorHISM,
	UHierarchicalInstancedStaticMeshComponent** WallWindowHISM,
	UHierarchicalInstancedStaticMeshComponent** WindowHISM,
	UHierarchicalInstancedStaticMeshComponent** DoorFrameHISM,
	UHierarchicalInstancedStaticMeshComponent** StairsHISM,
	UHierarchicalInstancedStaticMeshComponent** OverhangHISM,
	UHierarchicalInstancedStaticMeshComponent** IntDoorHISM,
	int FloorNumber,
	FVector StartLocation)
{
	int MaxX = BuildingDimensions.X - 1;
	int MaxY = BuildingDimensions.Y - 1;
	
	
	int XWindowInterval = BuildingDimensions.X / (WindowsPerSide.X + 1); 

	int YWindowInterval = BuildingDimensions.Y / (WindowsPerSide.Y + 1);

	
	for (int x = 0; x < BuildingDimensions.X; x++)
	{
		for (int y = 0; y < BuildingDimensions.Y; y++)
		{
			FVector Location = StartLocation + FVector(x * PieceSize, y * PieceSize, 0);
			
			FTransform Transform;
			Transform.SetLocation(Location);	
			
			bool bIsOnStairs = FloorNumber != 1 && x == 0 && (y == 1 || y == 2);

			if (!bIsOnStairs)
			{
				(*FloorHISM)->AddInstance(Transform);
			}

			
			if (x == 0 && y == 0 && FloorNumber < FloorCount)
			{
				FTransform StairsTransform;
				StairsTransform.SetRotation(FRotator(0, 180, 0).Quaternion());
				StairsTransform.SetLocation(Transform.GetLocation() + FVector(0, PieceSize/2, 0));				
				(*StairsHISM)->AddInstance(StairsTransform);	
			}
			
			// add corner piece to bottom left corner
			if (x == 0 && y == 0)
			{	
				FTransform CornerTransform;	
				
				CornerTransform.SetRotation(FRotator(0, 270, 0).Quaternion());
				CornerTransform.SetLocation(Transform.GetLocation() + FVector(-PieceSize/2 , -PieceSize/2, 0));
				(*WallCornerHISM)->AddInstance(CornerTransform);					
			}
			// add corner piece to top left corner
			
			
			else if (x == MaxX && y == 0)
			{	
				FTransform CornerTransform;	
				
				CornerTransform.SetRotation(FRotator(0, 0, 0).Quaternion());
				CornerTransform.SetLocation(Transform.GetLocation() + FVector(PieceSize /2 , -PieceSize/2, 0));
				(*WallCornerHISM)->AddInstance(CornerTransform);		
			}	
			// add corner piece to bottom right corner
			else if (x == 0 && y == MaxY)
			{		
				FTransform CornerTransform;	
				
				CornerTransform.SetRotation(FRotator(0, 180, 0).Quaternion());
				CornerTransform.SetLocation(Transform.GetLocation() + FVector(-PieceSize/2 , PieceSize/2, 0));
				(*WallCornerHISM)->AddInstance(CornerTransform);
			}
			// add corner piece to top right corner
			else if (x == MaxX && y == MaxY)
			{
				FTransform CornerTransform;	
				
				CornerTransform.SetRotation(FRotator(0, 90, 0).Quaternion());
				CornerTransform.SetLocation(Transform.GetLocation() + FVector(PieceSize/2 , PieceSize/2, 0));
				(*WallCornerHISM)->AddInstance(CornerTransform);		
			}
			
			// bottom wall
			if (x == 0)
			{
				FTransform WallTransform;
				WallTransform.SetRotation(FRotator(0, 90, 0).Quaternion());
				WallTransform.SetLocation(Transform.GetLocation() + FVector(-PieceSize/2 , 0, 0));

				if (y % YWindowInterval == 0)
				{
					(*WallWindowHISM)->AddInstance(WallTransform);
					if (WindowHISM)
					{
						(*WindowHISM)->AddInstance(WallTransform);
					}
				}
				else
				{
					(*WallHISM)->AddInstance(WallTransform);
				}
			}
			// left wall
			if (y == 0) 
			{
				FTransform WallTransform;
				WallTransform.SetRotation(FRotator(0, 180, 0).Quaternion());
				WallTransform.SetLocation(Transform.GetLocation() + FVector(0, -PieceSize/2 , 0));

				if (FloorNumber == 1 && x == BuildingDimensions.X /2) // front door
				{
					(*WallDoorHISM)->AddInstance(WallTransform);
					(*DoorFrameHISM)->AddInstance(WallTransform);
				}
				else if (x % XWindowInterval == 0)
				{
					(*WallWindowHISM)->AddInstance(WallTransform);
					if (WindowHISM)
					{
						(*WindowHISM)->AddInstance(WallTransform);
					}
				}
				else // normal wall
				{
					(*WallHISM)->AddInstance(WallTransform);	
				}
			}
			// top wall
			if (x == MaxX)
			{
				FTransform WallTransform;				
				WallTransform.SetRotation(FRotator(0, 270, 0).Quaternion());
				WallTransform.SetLocation(Transform.GetLocation() + FVector(PieceSize/2 , 0, 0));

				if (y % YWindowInterval == 0)
				{
					(*WallWindowHISM)->AddInstance(WallTransform);
					if (WindowHISM)
					{
						(*WindowHISM)->AddInstance(WallTransform);
					}
				}
				else
				{
					(*WallHISM)->AddInstance(WallTransform);
				}
			}
			// right wall
			if (y == MaxY)
			{
				FTransform WallTransform;
				WallTransform.SetRotation(FRotator(0, 0, 0).Quaternion());
				WallTransform.SetLocation(Transform.GetLocation() + FVector(0, PieceSize/2 , 0));

				if ( x % XWindowInterval == 0)
				{
					(*WallWindowHISM)->AddInstance(WallTransform);
					{
						(*WindowHISM)->AddInstance(WallTransform);
					}
				}
				else
				{
					(*WallHISM)->AddInstance(WallTransform);
				}
			}
		}
	}
}


void ABuildingCreator::CreateRoof(UHierarchicalInstancedStaticMeshComponent** RoofHISM,
	UHierarchicalInstancedStaticMeshComponent** RoofWallHISM, 
	FVector StartLocation)
{
	StartLocation+= FVector(-PieceSize/2, -PieceSize/2, 0);
	FTransform RoofTransform;		
	
	RoofTransform.SetLocation(
		StartLocation +
		FVector(BuildingDimensions.X * PieceSize/2, BuildingDimensions.Y * PieceSize/2, 0));			
	(*RoofHISM)->AddInstance(RoofTransform);	
	
	FTransform BRoofWallTransform;		
	BRoofWallTransform.SetLocation(
			StartLocation +
			FVector(BuildingDimensions.X * PieceSize/2, BuildingDimensions.Y * PieceSize, 0));
	(*RoofWallHISM)->AddInstance(BRoofWallTransform);	
	
	FTransform FRoofWallTransform;		
	FRoofWallTransform.SetLocation(
			StartLocation +
			FVector(BuildingDimensions.X * PieceSize/2, 0, 0));
	FRoofWallTransform.SetRotation(FRotator(0, 180, 0).Quaternion());

	(*RoofWallHISM)->AddInstance(FRoofWallTransform);	

}


void ABuildingCreator::SetBuildingDimensions()
{
	switch(BuildingSize)
	{
	case EBuildingSize::R2x2Tower:
		BuildingDimensions = FIntPoint(2, 2);
		break;		
	case EBuildingSize::R1x2:
		BuildingDimensions = FIntPoint(1, 2);
		break;
	case EBuildingSize::R2x2:
		BuildingDimensions = FIntPoint(2, 2);
		break;
	case EBuildingSize::R2x3:
		BuildingDimensions = FIntPoint(2, 3);
		break;
	case EBuildingSize::R2x4:
		BuildingDimensions = FIntPoint(2, 4);
		break;
	case EBuildingSize::R3x4:
		BuildingDimensions = FIntPoint(3, 4);
		break;
	case EBuildingSize::R3x5:
		BuildingDimensions = FIntPoint(3, 5);
		break;
	case EBuildingSize::R3x6:
		BuildingDimensions = FIntPoint(3, 6);
		break;
	case EBuildingSize::R3x7:
		BuildingDimensions = FIntPoint(3, 7);
		break;
	case EBuildingSize::R4x4:
		BuildingDimensions = FIntPoint(4, 4);
		break;
	case EBuildingSize::R4x5:
		BuildingDimensions = FIntPoint(4, 5);
		break;
	case EBuildingSize::R4x6:
		BuildingDimensions = FIntPoint(4, 6);
		break;
	case EBuildingSize::R4x7:
		BuildingDimensions = FIntPoint(4, 7);
		break;		
	}
}

void ABuildingCreator::CreateBuilding()
{	
	ClearBuilding();
	
	SetBuildingDimensions();
	
	
	UStaticMesh* RoofMesh = Roofs.FindRef(BuildingSize);
	Meshes.Add(EPieceType::Roof, RoofMesh);
	
	UStaticMesh* RoofWallMesh = RoofWalls.FindRef(BuildingSize);
	if (RoofWallMesh)
	{
		Meshes.Add(EPieceType::RoofWall, RoofWallMesh);
	}
	

	
	// loop through all building piece meshes
	for (const TPair<EPieceType, UStaticMesh*>& Pair : Meshes)
	{
		EPieceType Type = Pair.Key;
		UStaticMesh* Mesh = Pair.Value;		
		
		// create a hism
		UHierarchicalInstancedStaticMeshComponent* HISM = NewObject<UHierarchicalInstancedStaticMeshComponent>(this);
		HISM->SetStaticMesh(Mesh); // set the hism mesh as the mesh in the map
		
		// Attach to actor
		HISM->SetupAttachment(RootComponent);

		AddInstanceComponent(HISM);

		// Register component
		HISM->RegisterComponent();
	
		// add to the map of HISMs
		HISMs.Add(Type, HISM);		
	}
	
	

	


	FVector StartLocation = FVector(
		PieceSize/2 - PieceSize/2 * BuildingDimensions.X,
		PieceSize/2,
		0);
	
	UHierarchicalInstancedStaticMeshComponent** FoundationHISM = HISMs.Find(EPieceType::Foundation);
	UHierarchicalInstancedStaticMeshComponent** FoundationCornerHISM = HISMs.Find(EPieceType::FoundationCorner);
	UHierarchicalInstancedStaticMeshComponent** Foundation2SideHISM = HISMs.Find(EPieceType::Foundation2Side);
	UHierarchicalInstancedStaticMeshComponent** FoundationUHISM = HISMs.Find(EPieceType::FoundationU);
	UHierarchicalInstancedStaticMeshComponent** FoundationStairsHISM = HISMs.Find(EPieceType::FoundationStairs);
	
	// foundation
	CreateFoundation(
		FoundationHISM, 
		Foundation2SideHISM,
		FoundationUHISM,
		FoundationCornerHISM,
		FoundationStairsHISM,
		StartLocation - FVector(0,0,FoundationHeight));
	
	
	UHierarchicalInstancedStaticMeshComponent** GroundWallHISM = HISMs.Find(EPieceType::GroundWall);
	UHierarchicalInstancedStaticMeshComponent** WallHISM = HISMs.Find(EPieceType::Wall);
	UHierarchicalInstancedStaticMeshComponent** GroundWallDoorHISM = HISMs.Find(EPieceType::GroundWallDoor);
	UHierarchicalInstancedStaticMeshComponent** GroundWallWindowHISM = HISMs.Find(EPieceType::GroundWallWindow);
	UHierarchicalInstancedStaticMeshComponent** WallWindowHISM = HISMs.Find(EPieceType::WallWindow);
	UHierarchicalInstancedStaticMeshComponent** DoorFrameHISM = HISMs.Find(EPieceType::GroundDoorFrame);
	UHierarchicalInstancedStaticMeshComponent** InteriorDoorHISM = HISMs.Find(EPieceType::GroundWallDoor);
	UHierarchicalInstancedStaticMeshComponent** GroundCornerHISM = HISMs.Find(EPieceType::GroundCorner);
	UHierarchicalInstancedStaticMeshComponent** GroundFloorHISM = HISMs.Find(EPieceType::GroundFloor);
	UHierarchicalInstancedStaticMeshComponent** WindowHISM = HISMs.Find(EPieceType::WindowFrame);
	UHierarchicalInstancedStaticMeshComponent** GroundWindowHISM = HISMs.Find(EPieceType::GroundWindowFrame);
	UHierarchicalInstancedStaticMeshComponent** StairsHISM = HISMs.Find(EPieceType::Stairs);
	
	
	for (int i = 0; i < FloorCount; i++)
	{		
		if (i == 0)
		{
			CreateFloor(
			GroundWallHISM,
			GroundCornerHISM,
			GroundFloorHISM,
			GroundWallDoorHISM,
			GroundWallWindowHISM,
			GroundWindowHISM,
			DoorFrameHISM,
			StairsHISM,
			InteriorDoorHISM,
			i + 1,
			FVector(StartLocation.X, StartLocation.Y, StartLocation.Z + (PieceHeight * i)));	
		}
		else
		{
			CreateFloor(
			WallHISM,
			GroundCornerHISM,
			GroundFloorHISM,
			GroundWallDoorHISM,
			WallWindowHISM,
			WindowHISM,
			DoorFrameHISM,
			StairsHISM,
			InteriorDoorHISM,
			i + 1,
			FVector(StartLocation.X, StartLocation.Y, StartLocation.Z + (PieceHeight * i)));
		}
	}

	UHierarchicalInstancedStaticMeshComponent** RoofHISM = HISMs.Find(EPieceType::Roof);
	UHierarchicalInstancedStaticMeshComponent** RoofWallHISM = HISMs.Find(EPieceType::RoofWall);
	
	CreateRoof(RoofHISM, RoofWallHISM, StartLocation + FVector(0,0, PieceHeight * FloorCount));
}

void ABuildingCreator::ClearBuilding()
{
	for (auto& Pair : HISMs)
	{
		if (Pair.Value)
		{
			Pair.Value->ClearInstances();
			Pair.Value->DestroyComponent();
		}
	}
	
	

	HISMs.Empty();
}






