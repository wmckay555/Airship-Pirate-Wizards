// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyBase.h"

// Sets default values
AEnemyBase::AEnemyBase()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();

	EquipWeapon();

	UpdateWeapon(false, NULL);
	
}

// Called every frame
void AEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);



}

// Called to bind functionality to input
void AEnemyBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemyBase::EquipWeapon()
{
	FVector3d WeaponPosition;

	WeaponPosition = GetActorForwardVector() * WeaponAttachPoint.X;
	WeaponPosition += GetActorUpVector() * WeaponAttachPoint.Z;
	WeaponPosition += GetActorRightVector() * WeaponAttachPoint.Y;

	MyWeapon = GetWorld()->SpawnActor<ABaseWeapon>(DefaultWeapon, WeaponPosition, GetActorRotation());
	MyWeapon->Equip();
	MyWeapon->AttachToComponent(this->GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, FName("Right Weapon Socket"));
	


}

void AEnemyBase::EnemyDropWeapon()
{
	MyWeapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	//MyWeapon->SetActorLocation(MyWeapon->GetActorLocation() + (GetActorForwardVector() * 100));
	MyWeapon->DropWeapon();
}

void AEnemyBase::UpdateWeapon(bool AimAtPlayer, ACharacter* Player)
{

	if (MyWeapon != NULL)
	{
		//aim the weapon forward unless enemy is supposed to be aiming at the player
		FVector3d EnemyPosition = GetActorLocation();
		FVector3d EnemyForward = GetActorForwardVector();
		FVector3d RayCastEnd = EnemyPosition + (EnemyForward * 10000);

		if (AimAtPlayer)
		{
			MyWeapon->UpdateAim(Player->GetActorLocation());
		}
		else
		{
			MyWeapon->UpdateAim(RayCastEnd);
		}
	}
}

void AEnemyBase::FireWeapon()
{
	MyWeapon->FireWeapon();

}

void AEnemyBase::EndFireWeapon()
{

	MyWeapon->EndFireWeapon();
}

void AEnemyBase::Die()
{
	EndFireWeapon();
	EnemyDropWeapon();
}

