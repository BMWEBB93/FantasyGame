// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldEnvironmentSubsystem.h"
#include  "WaveSettings.h"

UWorldEnvironmentSubsystem::UWorldEnvironmentSubsystem()
{
	WaveSettings.SetNum(4);

	WaveSettings[0] = FWaveSettings(.15f, .002f, 30.f, FVector2D(1.f, -.2f));
	WaveSettings[1] = FWaveSettings(.17f, .002f, 30.f, FVector2D(.5f, 1.f));
	WaveSettings[2] = FWaveSettings(.15f, .002f, 30.f, FVector2D(-1.f, -.9f));
	WaveSettings[3] = FWaveSettings(.17f, .002f, 30.f, FVector2D(.2f, .8f));
}

TStatId UWorldEnvironmentSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(
		  UWorldEnvironmentSubsystem,
		  STATGROUP_Tickables
	  );
}

void UWorldEnvironmentSubsystem::HandleDayNightCycle()
{
	// float that represents the suns position from 0 to 1 
	float SunPos = Hours / 24.f + Minutes / 60.f / 24.f;
	float SunAngle = SunPos * 360.f;	
	if (IsValid(Sun))
	{
		Sun->SetActorRotation(FRotator(SunAngle  + 90.f, 0.f, 0.f));
	}
	else
	{
		FindSun();
	}
}

float UWorldEnvironmentSubsystem::GetWaterHeightAtLocation(const FVector& Location) const
{
	const float Time = GetWorld()->GetTimeSeconds();

	float Height = 0.f;


	for (int32 i = 0; i < WaveSettings.Num(); i++)
	{
		const FWaveSettings& Wave = WaveSettings[i];

		const FVector2D Direction = Wave.WaveDirection;

		const float Distance =
			FVector2D::DotProduct(
				FVector2D(Location.X, Location.Y),
				Direction
			);

		const float Phase =
			(Distance * Wave.WaveFrequency) +
			(Time * Wave.WaveSpeed);

		const float WaveContribution =
			Wave.WaveAmplitude * FMath::Sin(Phase);

		Height += WaveContribution;

		UE_LOG(LogTemp, Warning,
			TEXT("Wave %d | Direction: %s | Frequency: %.3f | Speed: %.3f | Amplitude: %.3f | Distance: %.3f | Phase: %.3f | Contribution: %.3f"),
			i,
			*Direction.ToString(),
			Wave.WaveFrequency,
			Wave.WaveSpeed,
			Wave.WaveAmplitude,
			Distance,
			Phase,
			WaveContribution
		);
	}

	UE_LOG(LogTemp, Warning,
		TEXT("Final Water Height: %.3f"),
		Height
	);

	return Height;
}

void UWorldEnvironmentSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	HandleTime(DeltaTime);
	
	UpdateTime(TimeString);
	
	HandleDayNightCycle();
	
	UpdateOceanParameters();

}

void UWorldEnvironmentSubsystem::FindSun()
{
	for (TActorIterator<ADirectionalLight> It(GetWorld()); It; ++It)
	{
		ADirectionalLight* Light = *It;

		if (Light->ActorHasTag(TEXT("Sun")))
		{
			Sun = Light;
		}
	}
}

void UWorldEnvironmentSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	FindSun();
	
	
	if (OceanMPC)
	{
		OceanMPCInstance =
			GetWorld()->GetParameterCollectionInstance(OceanMPC);

		
	
		
		UpdateOceanParameters();
	}

}



void UWorldEnvironmentSubsystem::HandleTime(float DeltaTime)
{
	// Increment seconds by delta time
	Seconds += DeltaTime * TimeRate;
	
	// Increase minutes when seconds reach 60
	while (Seconds >= 60.f)
	{
		Seconds -= 60.f;
		Minutes++;
	}
	
	// Increase hours when minutes reach 60
	while (Minutes >= 60)
	{
		Minutes -= 60;
		Hours++;
	}
	
	// Increase Days when hours reach 24
	while (Hours >= 24)
	{
		Hours -= 24;
		Days++;
	}
	
	// Create Time String
	TimeString = FString::Printf(
	   TEXT("Day %d - %02d:%02d:%02d"),
	   Days,
	   Hours,
	   Minutes,
	   FMath::FloorToInt(Seconds)
   ); 
}
