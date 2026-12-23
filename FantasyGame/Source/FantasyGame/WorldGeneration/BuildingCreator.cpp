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

			// add stairs if over 1 floors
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
				
				CornerTransform.SetLocation(Transform.GetLocation() + FVector(-PieceSize/2 , -PieceSize/2, 0));
				
				if (FloorNumber == 1 && FloorCount > 1)
				{
					CornerTransform.SetRotation(FRotator(0, 90, 0).Quaternion());
					CornerTransform.SetLocation(CornerTransform.GetLocation() + FVector(0, PieceSize/2, 0));
					(*OverhangEndLHISM)->AddInstance(CornerTransform);		
				}
				else
				{
					CornerTransform.SetRotation(FRotator(0, 270, 0).Quaternion());
					(*WallCornerHISM)->AddInstance(CornerTransform);
				}
									
			}
			
			// add corner piece to top left corner			
			else if (x == MaxX && y == 0)
			{	
				FTransform CornerTransform;	
				
				CornerTransform.SetRotation(FRotator(0, 0, 0).Quaternion());
				CornerTransform.SetLocation(Transform.GetLocation() + FVector(PieceSize /2 , -PieceSize/2, 0));
				
				if (FloorNumber == 1 && FloorCount > 1)
				{
					CornerTransform.SetRotation(FRotator(0, 270, 0).Quaternion());
					CornerTransform.SetLocation(CornerTransform.GetLocation() + FVector(0, PieceSize/2, 0));
					(*OverhangEndRHISM)->AddInstance(CornerTransform);		
				}
				else
				{
					(*WallCornerHISM)->AddInstance(CornerTransform);		
				}
				
			}	
			// add corner piece to bottom right corner
			else if (x == 0 && y == MaxY)
			{		
				FTransform CornerTransform;	
				
				CornerTransform.SetRotation(FRotator(0, 180, 0).Quaternion());
				CornerTransform.SetLocation(Transform.GetLocation() + FVector(-PieceSize/2 , PieceSize/2, 0));
				
				// add overhang corner
				if (FloorNumber == 1&& FloorCount > 1)
				{
					(*OverhangCornerHISM)->AddInstance(CornerTransform);	
				}
				else if (FloorNumber > 1 && FloorCount > 1)
				{
					(*OverhangCornerTopHISM)->AddInstance(CornerTransform);	
				}
				else
				{
					(*WallCornerHISM)->AddInstance(CornerTransform);
				}
			}
			// add corner piece to top right corner
			else if (x == MaxX && y == MaxY)
			{
				FTransform CornerTransform;	
				
				CornerTransform.SetRotation(FRotator(0, 90, 0).Quaternion());
				CornerTransform.SetLocation(Transform.GetLocation() + FVector(PieceSize/2 , PieceSize/2, 0));
				
				// add overhang corner
				if (FloorNumber == 1&& FloorCount > 1)
				{
					(*OverhangCornerHISM)->AddInstance(CornerTransform);	
				}
				else if (FloorNumber > 1 && FloorCount > 1)
				{
					(*OverhangCornerTopHISM)->AddInstance(CornerTransform);	
				}
				else
				{
					(*WallCornerHISM)->AddInstance(CornerTransform);
				}						
			}
			
			
			// right wall
			if (y == MaxY)
			{
				if (FloorNumber > 1 )
				{
					FTransform HalfWallTransform;
					HalfWallTransform.SetLocation(Transform.GetLocation() + FVector(0, PieceSize/2, 0));
					HalfWallTransform.SetRotation(FRotator(0, 270, 0).Quaternion());
					(*HalfFloorHISM)->AddInstance(HalfWallTransform);
				}
				
				
				FTransform WallTransform;
				WallTransform.SetRotation(FRotator(0, 0, 0).Quaternion());
				WallTransform.SetLocation(Transform.GetLocation() + FVector(0, PieceSize/2 , 0));				
				
				
				if (FloorNumber > 1 && FloorCount > 1) // if on 2nd floor
				{	
					FTransform OverhangRoofTransform;
					OverhangRoofTransform.SetLocation(WallTransform.GetLocation() + FVector(0 , 0, PieceHeight));
					(*OverhangRoofHISM)->AddInstance(OverhangRoofTransform); // add overhang roof
					
					WallTransform.SetLocation(WallTransform.GetLocation() + FVector(0, PieceSize/2, 0));
				}
				
				if (FloorNumber == 1 && FloorCount > 1) // if on 1st floor
				{
					
					if (x == 0 || x == MaxX)
					{
						continue;
					}
					(*OverhangHISM)->AddInstance(WallTransform); // add overhang
				}
				else if ( x % XWindowInterval == 0 && x != 0 && x != MaxX)  // check if should place a window
				{
					(*WallWindowHISM)->AddInstance(WallTransform);
					{
						(*WindowHISM)->AddInstance(WallTransform);
					}
				}
				else if ((x != 0 && x != MaxX) || FloorNumber == 1)
				{
					(*WallHISM)->AddInstance(WallTransform);
				}
			}
			
			// bottom wall
			if (x == 0)
			{
				if (FloorNumber > 1)
				{
					FTransform HalfWallTransform;
					HalfWallTransform.SetLocation(Transform.GetLocation() + FVector(-PieceSize/2, 0, 0));
					(*HalfFloorHISM)->AddInstance(HalfWallTransform);
				}
				
				
				FTransform WallTransform;
				WallTransform.SetRotation(FRotator(0, 90, 0).Quaternion());
				WallTransform.SetLocation(Transform.GetLocation() + FVector(-PieceSize/2 , 0, 0));

				
				if (FloorNumber > 1 && FloorCount > 1)
				{
					if (y == MaxY)
					{
						continue;
					}
					WallTransform.SetLocation(WallTransform.GetLocation() + FVector(-PieceSize/2, 0, 0));
				}
				
				if (FloorNumber == 1&& FloorCount > 1)
				{
					if (y == MaxY)
					{
						continue;
					}
					(*OverhangHISM)->AddInstance(WallTransform); // add overhang
				}			
				else if (y % YWindowInterval == 0) // check if should place a window
				{
					(*WallWindowHISM)->AddInstance(WallTransform); // add wall with window slot
					if (WindowHISM)
					{
						(*WindowHISM)->AddInstance(WallTransform); // add window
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
				
				else if (x % XWindowInterval == 0)  // check if should place a window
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
				if (FloorNumber > 1)
				{
					FTransform HalfWallTransform;
					HalfWallTransform.SetLocation(Transform.GetLocation() + FVector(PieceSize/2, 0, 0));
					HalfWallTransform.SetRotation(FRotator(0, 180, 0).Quaternion());

					(*HalfFloorHISM)->AddInstance(HalfWallTransform);
				}
				
				
				FTransform WallTransform;				
				WallTransform.SetRotation(FRotator(0, 270, 0).Quaternion());
				WallTransform.SetLocation(Transform.GetLocation() + FVector(PieceSize/2 , 0, 0));

				if (FloorNumber > 1 && FloorCount > 1)
				{
					if (y == MaxY)
					{
						continue;
					}
					WallTransform.SetLocation(WallTransform.GetLocation() + FVector(PieceSize/2, 0, 0));
				}
				
				if (FloorNumber == 1 && FloorCount > 1)
				{
					if (y == MaxY)
					{
						continue;
					}
					
					(*OverhangHISM)->AddInstance(WallTransform); // add overhang
				}
				else if (y % YWindowInterval == 0)  // check if should place a window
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
		
		}
	}
}


void ABuildingCreator::CreateRoof(UHierarchicalInstancedStaticMeshComponent** RoofHISM,
	UHierarchicalInstancedStaticMeshComponent** RoofWallHISM, 
	FVector StartLocation)
{
	StartLocation+= FVector(-PieceSize/2, -PieceSize/2, 0);
	FTransform RoofTransform;		
	
	FVector RoofScale = FVector(1.f, 1.f, 1.f);
	if (FloorCount > 1)
	{
		RoofScale = FVector(1.1f, 1.f, 1.f);
	}
		
	
	RoofTransform.SetLocation(
		StartLocation +
		FVector(BuildingDimensions.X * PieceSize/2, BuildingDimensions.Y * PieceSize/2, 0));	
	
	RoofTransform.SetScale3D(RoofScale);
	(*RoofHISM)->AddInstance(RoofTransform);	
	
	
	
	FTransform BRoofWallTransform;		
	BRoofWallTransform.SetLocation(
			StartLocation +
			FVector(BuildingDimensions.X * PieceSize/2, BuildingDimensions.Y * PieceSize, 0));
	
	BRoofWallTransform.SetScale3D(RoofScale);

	(*RoofWallHISM)->AddInstance(BRoofWallTransform);	
	
	
	FTransform FRoofWallTransform;		
	FRoofWallTransform.SetLocation(
			StartLocation +
			FVector(BuildingDimensions.X * PieceSize/2, 0, 0));
	FRoofWallTransform.SetRotation(FRotator(0, 180, 0).Quaternion());
	FRoofWallTransform.SetScale3D(RoofScale);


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
	UHierarchicalInstancedStaticMeshComponent** FloorHISM = HISMs.Find(EPieceType::Floor);
	UHierarchicalInstancedStaticMeshComponent** HalfFloorHISM = HISMs.Find(EPieceType::HalfFloor);
	UHierarchicalInstancedStaticMeshComponent** WindowHISM = HISMs.Find(EPieceType::WindowFrame);
	UHierarchicalInstancedStaticMeshComponent** GroundWindowHISM = HISMs.Find(EPieceType::GroundWindowFrame);
	UHierarchicalInstancedStaticMeshComponent** StairsHISM = HISMs.Find(EPieceType::Stairs);
	
	UHierarchicalInstancedStaticMeshComponent** OverHangHISM = HISMs.Find(EPieceType::OverHang);
	UHierarchicalInstancedStaticMeshComponent** OverHangCornerHISM = HISMs.Find(EPieceType::OverHangCorner);
	UHierarchicalInstancedStaticMeshComponent** OverHangCornerTopHISM = HISMs.Find(EPieceType::OverHangCornerTop);
	UHierarchicalInstancedStaticMeshComponent** OverHangEndLHISM = HISMs.Find(EPieceType::OverHangEndL);
	UHierarchicalInstancedStaticMeshComponent** OverHangEndRHISM = HISMs.Find(EPieceType::OverHangEndR);
	UHierarchicalInstancedStaticMeshComponent** OverHangRoofHISM = HISMs.Find(EPieceType::OverHangRoof);
	
	
	
	
	for (int i = 0; i < FloorCount; i++)
	{		
		if (i == 0)
		{
			CreateFloor(
			GroundWallHISM,
			GroundCornerHISM,
			GroundFloorHISM,
			HalfFloorHISM,
			GroundWallDoorHISM,
			GroundWallWindowHISM,
			GroundWindowHISM,
			DoorFrameHISM,
			StairsHISM,
			OverHangHISM,
			OverHangCornerHISM,
			OverHangCornerTopHISM,
			OverHangEndLHISM,
			OverHangEndRHISM,
			OverHangRoofHISM,
			InteriorDoorHISM,
			i + 1,
			FVector(StartLocation.X, StartLocation.Y, StartLocation.Z + (PieceHeight * i)));	
		}
		else
		{
			CreateFloor(
			WallHISM,
			GroundCornerHISM,
			FloorHISM,
			HalfFloorHISM,
			GroundWallDoorHISM,
			WallWindowHISM,
			WindowHISM,
			DoorFrameHISM,
			StairsHISM,
			OverHangHISM, 
			OverHangCornerHISM,
			OverHangCornerTopHISM,
			OverHangEndLHISM,
			OverHangEndRHISM,
			OverHangRoofHISM,
			InteriorDoorHISM,
			i + 1,
			FVector(StartLocation.X, StartLocation.Y, StartLocation.Z + (PieceHeight * i)));
		}
	}

	UHierarchicalInstancedStaticMeshComponent** RoofHISM = HISMs.Find(EPieceType::Roof);
	UHierarchicalInstancedStaticMeshComponent** RoofWallHISM = HISMs.Find(EPieceType::RoofWall);
	
	CreateRoof(RoofHISM, RoofWallHISM, StartLocation + FVector(0,0, PieceHeight * FloorCount + 20.f));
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






