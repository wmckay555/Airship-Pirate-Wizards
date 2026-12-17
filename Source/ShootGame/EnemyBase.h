// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "BaseWeapon.h"
#include "EnemyBase.generated.h"

UCLASS(Blueprintable)
class SHOOTGAME_API AEnemyBase : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AEnemyBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditAnywhere, Category = "Status")
	float HitPoints;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	TSubclassOf<class ABaseWeapon> DefaultWeapon;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Weapon")
	ABaseWeapon* MyWeapon;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	FVector3d WeaponAttachPoint;
	
	void EquipWeapon();

	void EnemyDropWeapon();

	UFUNCTION(BlueprintCallable)
	void UpdateWeapon(bool AimAtPlayer, ACharacter* Player);

	UFUNCTION(BlueprintCallable)
	void FireWeapon();

	UFUNCTION(BlueprintCallable)
	void EndFireWeapon();

	UFUNCTION(BlueprintCallable)
	void Die();

};
