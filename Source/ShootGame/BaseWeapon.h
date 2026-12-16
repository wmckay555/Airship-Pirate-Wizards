// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "BaseProjectile.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseWeapon.generated.h"


UCLASS()
class SHOOTGAME_API ABaseWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseWeapon();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	float MuzzlePosition;

	FVector3d ProjectileSpawnPosition;

	UPROPERTY(EditAnywhere)
	bool IsAutomatic;
	UPROPERTY(EditAnywhere)
	bool Autofiring;

	UPROPERTY(EditAnywhere)
	float DelayBetweenShots;

	UPROPERTY(EditAnywhere)
	float ReloadTime;

	UPROPERTY(EditAnywhere)
	float AimSpreadRate;

	UPROPERTY(EditAnywhere)
	float MagazineSize;

	UPROPERTY(EditAnywhere)
	float MaxDispursion;

	UPROPERTY(EditAnywhere)
	bool DestroyOnUnequip;

	UPROPERTY(VisibleAnywhere)
	float AimDispersionReductionExponent = 1.5f;
	UPROPERTY(VisibleAnywhere)
	float AimDispersionReductionFlatMod = 0.9f;
	
	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	float CurrentAimSpread;

	float TimeUntilNextShot;
	bool PlayerADS;
	bool PlayerCrouch;

	bool Equipped;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void FireWeapon();

	void EndFireWeapon();

	void UpdateAim(FVector3d AimTargetPosition);

	void SetStances(bool ADS, bool Crouch);

	void PlayerJumped();

	void DropWeapon();

	void Equip();

	bool CheckEquipStatus();

	UPROPERTY(EditAnywhere)
	TSubclassOf<class ABaseProjectile> MyProjectile;

	UPROPERTY(EditAnywhere)
	AActor* MyBP;

	 
};
