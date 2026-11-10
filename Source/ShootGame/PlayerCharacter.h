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

	//function for directional movement
	void Move(const FInputActionValue& Value);

	//move camera around
	void LookAround(const FInputActionValue& Value);

	//adjust camera boom length
	void UpdateCameraBoomLength(float DeltaTime);

	//ADS start
	void AimDownSightStart(const FInputActionValue& Value);
	//ADS end
	void AimDownSightEnd(const FInputActionValue& Value);

	//function for taking all stance flags and setting player attributes off of them
	void SetStanceBasedVars();

	//Equip a weapon
	void EquipWeapon(ABaseWeapon Weapon);

	//camera vars for camera positions and ADS speed
	UPROPERTY(EditAnywhere)
	float CameraBoomBaseLength;
	UPROPERTY(EditAnywhere)
	float CameraBoomZoomLength;
	UPROPERTY(EditAnywhere)
	float CameraZoomSpeed;

	//movement speed vars
	UPROPERTY(EditAnywhere)
	float BaseMovementSpeed;
	UPROPERTY(EditAnywhere)
	float ADSSpeedMultiplier;
	UPROPERTY(EditAnywhere)
	float CrouchSpeedMultiplier;

	//Aim sense vars
	UPROPERTY(EditAnywhere)
	float BaseAimSensitivity;
	UPROPERTY(EditAnywhere)
	float ADSAimSensitivity;
	UPROPERTY(EditAnywhere)
	float VerticalAimSensitivity;



public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = CamerSet, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;
	class UCameraComponent* PlayerCamera;

public:

	FORCEINLINE USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	FORCEINLINE UCameraComponent* GetPlayerCamera() const { return PlayerCamera; }

	UPROPERTY(EditAnywhere)
	TSubclassOf<class ABaseWeapon> MyEquippedWeapon;

};
