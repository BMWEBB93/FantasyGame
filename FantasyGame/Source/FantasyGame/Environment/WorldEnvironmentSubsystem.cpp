// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldEnvironmentSubsystem.h"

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

void UWorldEnvironmentSubsystem::UpdateOceanParameters()
{
	
}

void UWorldEnvironmentSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	HandleTime(DeltaTime);
	
	UpdateTime(TimeString);
	
	HandleDayNightCycle();
	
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
