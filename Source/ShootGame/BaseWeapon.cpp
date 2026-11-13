// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseWeapon.h"
#include "BaseProjectile.h"
#include <Kismet/KismetMathLibrary.h>

FVector3d ProjectileSpawnPosition;

float TimeUntilNextShot;
float CurrentAimSpread;
bool Autofiring;
float AimDispersionReductionExponent;
float AimDispersionReductionFlatMod;

// Sets default values
ABaseWeapon::ABaseWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	

}

// Called when the game starts or when spawned
void ABaseWeapon::BeginPlay()
{
	Super::BeginPlay();
	TimeUntilNextShot = 0;
	Autofiring = false;
	CurrentAimSpread = 1;
	AimDispersionReductionExponent = 1.1f;
	AimDispersionReductionFlatMod = .9f;
}

// Called every frame
void ABaseWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (TimeUntilNextShot > 0) 
	{
		TimeUntilNextShot -= DeltaTime;
	}

	if (Autofiring)
	{
		FireWeapon();
	}

	float AimDispDiff = CurrentAimSpread - 1;
	float Step = (FMath::Pow(CurrentAimSpread, AimDispersionReductionExponent) + AimDispersionReductionFlatMod) * DeltaTime;

	if (AimDispDiff <= Step)
	{
		CurrentAimSpread = 1;
	}
	else
	{
		CurrentAimSpread -= Step;
	}

	//if (GEngine)
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("current aim spread =: %f"), CurrentAimSpread));
}

void ABaseWeapon::FireWeapon()
{
	if (TimeUntilNextShot <= 0)
	{
		float LaunchAngle = FMath::FRand() * 6.28318530718;
		float LaunchSteepness = (CurrentAimSpread - 1) * (3.14159265359 / 180);

		FVector3d NewAimDir;

		NewAimDir.Y = FMath::Cos(LaunchAngle) * FMath::Sin(LaunchSteepness);
		NewAimDir.Z = FMath::Sin(LaunchAngle) * FMath::Sin(LaunchSteepness);
		NewAimDir.X = FMath::Cos(LaunchSteepness);

		if (GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("current aim vector =: %f , %f , %f"), NewAimDir.X, NewAimDir.Y, NewAimDir.Z));
		if (GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("current aim spread =: %f"), CurrentAimSpread));

		float Yaw = FMath::Atan2(NewAimDir.Y, NewAimDir.X);
		float Pitch = -FMath::Asin(NewAimDir.Z);

		FRotator NewRot;
		NewRot = GetActorRotation();
		NewRot.Add(Pitch, Yaw, 0);

		GetWorld()->SpawnActor<ABaseProjectile>(MyProjectile, ProjectileSpawnPosition, NewRot);


		CurrentAimSpread *= AimSpreadRate;
		if (CurrentAimSpread > MaxDispursion)
		{
			CurrentAimSpread = MaxDispursion;
		}
		TimeUntilNextShot = DelayBetweenShots;
	}
	if (IsAutomatic)
	{
		Autofiring = true;
	}
}

void ABaseWeapon::EndFireWeapon()
{
	Autofiring = false;


}

void ABaseWeapon::UpdateAim(FVector3d AimTargetPosition)
{
	
	SetActorRotation(UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), AimTargetPosition));


	ProjectileSpawnPosition = GetActorLocation() + GetActorForwardVector() * MuzzlePosition;
	

}

