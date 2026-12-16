// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseWeapon.h"
#include "BaseProjectile.h"
#include <Kismet/KismetMathLibrary.h>
#include <Misc/OutputDeviceNull.h>

FOutputDeviceNull ar;
const FString DropCommand = FString::Printf(TEXT("SetSimulatePhysics_func true"));
const FString HoldCommand = FString::Printf(TEXT("SetSimulatePhysics_func false"));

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
	PlayerADS = false;

	MyBP = this;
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

	//reduce current aim diepersion once per frame
	float AimDispDiff = CurrentAimSpread - 1;
	float Step = (FMath::Pow(CurrentAimSpread, AimDispersionReductionExponent) + AimDispersionReductionFlatMod) * DeltaTime;

	//if the reduction would take it below 1 set it to 1 instead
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

		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("autofiring")));
		//convert to radians to do trig functions
		float LaunchAngle = FMath::FRand() * 6.283185;
		float LaunchSteepness = (CurrentAimSpread - 1) * (3.141592 / 180);

		//assign a randomness to the steepness with a bias to the outer edge of the cone
		LaunchSteepness *= FMath::Pow(FMath::FRand(), .33);

		//create a vector to use to get the pitch and yaw from the spherical coordinates 
		FVector3d NewAimDir;

		NewAimDir.Y = FMath::Cos(LaunchAngle) * FMath::Sin(LaunchSteepness);
		NewAimDir.Z = FMath::Sin(LaunchAngle) * FMath::Sin(LaunchSteepness);
		NewAimDir.X = FMath::Cos(LaunchSteepness);

		//get the pitch and yaw from the vector
		float Yaw = FMath::Atan2(NewAimDir.Y, NewAimDir.X);
		float Pitch = -FMath::Asin(NewAimDir.Z);

		/*	
		if (GEngine)
		{
			DrawDebugLine(GetWorld(), ProjectileSpawnPosition, ProjectileSpawnPosition + (NewAimDir * 1000), FColor::Red, false, 15.0f, 0.0f, 2.0f);
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("current aim vector =: %f , %f , %f"), NewAimDir.X, NewAimDir.Y, NewAimDir.Z));
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("current aim spread =: %f"), CurrentAimSpread));
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("pitch and yaw =: %f, %f"), Pitch, Yaw));
		}
		*/
		

		//convert back to degrees because rotator add uses degrees
		Yaw *= (180 / 3.141592);
		Pitch *= (180 / 3.141592);

		//add the rotation to the rotator and spawn the projectile 
		FRotator NewRot;
		NewRot = GetActorRotation();
		NewRot.Add(Pitch, Yaw, 0);

		GetWorld()->SpawnActor<ABaseProjectile>(MyProjectile, ProjectileSpawnPosition, NewRot);

		//update aim spread
		if (PlayerADS && PlayerCrouch) { CurrentAimSpread *= (FMath::Pow(AimSpreadRate, .8)); }
		else if(PlayerCrouch || PlayerADS) { CurrentAimSpread *= (FMath::Pow(AimSpreadRate, .9)); }
		else { CurrentAimSpread *= AimSpreadRate; }

		if (CurrentAimSpread > MaxDispursion)
		{
			CurrentAimSpread = MaxDispursion;
		}
		TimeUntilNextShot = DelayBetweenShots;
	}
	//turn on auto fire if this weapon has autofire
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

void ABaseWeapon::SetStances(bool ADS, bool Crouch)
{
	PlayerADS = ADS;
	PlayerCrouch = Crouch;
}

void ABaseWeapon::PlayerJumped()
{
	CurrentAimSpread += 15;
}

void ABaseWeapon::DropWeapon()
{
	Equipped = false;

	if (MyBP) {
		MyBP->CallFunctionByNameWithArguments(*DropCommand, ar, NULL, true);
	}

	if (DestroyOnUnequip == true)
	{
		Destroy();
	}
}

void ABaseWeapon::Equip()
{
	if (MyBP) {
		MyBP->CallFunctionByNameWithArguments(*HoldCommand, ar, NULL, true);
	}
	Equipped = true;
}

bool ABaseWeapon::CheckEquipStatus()
{
	return Equipped;
}

