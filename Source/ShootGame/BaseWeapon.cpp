// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseWeapon.h"
#include "BaseProjectile.h"
#include <Kismet/KismetMathLibrary.h>

FVector3d ProjectileSpawnPosition;

float TimeUntilNextShot;
float CurrentAimSpread;
bool Autofiring;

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

}

void ABaseWeapon::FireWeapon()
{
	if (TimeUntilNextShot <= 0)
	{
		GetWorld()->SpawnActor<ABaseProjectile>(MyProjectile, ProjectileSpawnPosition, GetActorRotation());
		TimeUntilNextShot = DelayBetweenShots;
		if (IsAutomatic)
		{
			Autofiring = true;
		}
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

