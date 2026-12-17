// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "BaseWeapon.h"
#include "PlayerCharacter.generated.h"

UCLASS()
class SHOOTGAME_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//Default player mapping context
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* PlayerMappingContext;



	//input action move
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* MoveAction;

	//camera rotation pitch and yaw action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* LookAroundAction;

	//jump action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* JumpAction;

	//aim down sight action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* AdsAction;

	//Fire action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* FireAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* InteractAction;

	//function for directional movement
	void Move(const FInputActionValue& Value);

	//move camera around
	void LookAround(const FInputActionValue& Value);

	//adjust camera boom length
	void UpdateCameraBoomLength(float DeltaTime);

	//Jump function
	void JumpingAction();

	//ADS start
	void AimDownSightStart(const FInputActionValue& Value);
	//ADS end
	void AimDownSightEnd(const FInputActionValue& Value);



	//Equip a weapon
	void EquipWeapon(ABaseWeapon* Weapon);

	//fire weapon
	void FireWeapon();
	void EndFireWeapon();

	//update projectile spawn location
	void UpdateWeapon();

	void PlayerDropWeapon();

	void GetInteractTarget();

	void Interact();

	UPROPERTY(EditAnywhere)
	AActor* CurrentInteractTarget;

	//camera vars for camera positions and ADS speed
	UPROPERTY(EditAnywhere, Category = "Camera")
	float CameraBoomBaseLength;
	UPROPERTY(EditAnywhere, Category = "Camera")
	float CameraBoomZoomLength;
	UPROPERTY(EditAnywhere, Category = "Camera")
	float CameraZoomSpeed;

	//movement speed vars
	UPROPERTY(EditAnywhere, Category = "Movement")
	float BaseMovementSpeed;
	UPROPERTY(EditAnywhere, Category = "Movement")
	float ADSSpeedMultiplier;
	UPROPERTY(EditAnywhere, Category = "Movement")
	float CrouchSpeedMultiplier;

	//Aim sense vars
	UPROPERTY(EditAnywhere, Category = "Aiming")
	float BaseAimSensitivity;
	UPROPERTY(EditAnywhere, Category = "Aiming")
	float ADSAimSensitivity;
	UPROPERTY(EditAnywhere, Category = "Aiming")
	float VerticalAimSensitivity;

	//Weapon vars
	UPROPERTY(EditAnywhere, Category = "Weapon")
	FVector3d WeaponAttachPoint;



	UPROPERTY(EditAnywhere)
	float InteractDistance = 200;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	ABaseWeapon* MyWeapon;


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//function for taking all stance flags and setting player attributes off of them
	void SetStanceBasedVars();

	UPROPERTY(BlueprintReadOnly, Category = "Aiming", meta = (AllowPrivateAccess = "true"))
	bool CurrentlyADSing;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	float CurrentAimSpread;

private:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = CamerSet, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;
	class UCameraComponent* PlayerCamera;

public:

	FORCEINLINE USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	FORCEINLINE UCameraComponent* GetPlayerCamera() const { return PlayerCamera; }

	UPROPERTY(EditAnywhere, Category = "Weapon")
	TSubclassOf<class ABaseWeapon> DefaultWeapon;

};
