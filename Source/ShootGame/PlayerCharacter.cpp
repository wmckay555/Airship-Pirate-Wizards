// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BaseWeapon.h"

float CurrentMoveSpeed;
float CurrentAimSpeed;

float CameraBoomTargetLength;
float CameraBoomCurrentLength;


bool CurrentlyCrouching;
bool CurrentlyJumping;


AActor* Self;

APlayerCharacter::APlayerCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CamerBoom"));
	CameraBoom->SetupAttachment(RootComponent);

	//set up camera zoom vars for ADS
	CameraBoomBaseLength = 300.0f;
	CameraBoomZoomLength = 100.0f;
	CameraBoomTargetLength = CameraBoomBaseLength;
	CameraBoomCurrentLength = CameraBoomBaseLength;
	CameraZoomSpeed = 1500.0f;

	//init movement vars
	BaseMovementSpeed = 1.0f;
	ADSSpeedMultiplier = 0.6f;
	CrouchSpeedMultiplier = 0.4f;
	CurrentMoveSpeed = BaseMovementSpeed;

	//init aim sense vars
	BaseAimSensitivity = 0.5f;
	ADSAimSensitivity = 0.6f;
	VerticalAimSensitivity = 0.5f;
	CurrentAimSpeed = BaseAimSensitivity;

	//initialize camera boom length variables and create the camera
	CameraBoom->TargetArmLength = CameraBoomCurrentLength;
	CameraBoom->bUsePawnControlRotation = true;

	PlayerCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("PlayerCamera"));
	PlayerCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	PlayerCamera->bUsePawnControlRotation = true;

	/*
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = true;
	bUseControllerRotationRoll = false;
	*/

	//set rotation and jump variables
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f , 0.0f);
	GetCharacterMovement()->JumpZVelocity = 500.0f;
	GetCharacterMovement()->AirControl = 0.2f;

	//init stance vars
	CurrentlyADSing = false;
	CurrentlyCrouching = false;

	//save a variable that points to this actor for future use
	Self = this;
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(PlayerMappingContext, 0);
		}
	}

	EquipWeapon(NULL);

}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
	if (Controller != nullptr)
	{
		//get the 2d vector for our movement, x is forwards and backwards y is right and left
		FVector2D MovementVector = Value.Get<FVector2D>() * CurrentMoveSpeed;

		//get forward and right direction
		const FRotator Rotation = Controller->GetControlRotation();
		//filter out pitch and roll to prevent character from walking up into the air
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		//add movement forward or right
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);


	}
}


void APlayerCharacter::LookAround(const FInputActionValue& Value)
{

	const FVector2D LookAroundVector = Value.Get<FVector2D>();
	const float TurnScaleFactor = CurrentAimSpeed;
	AddControllerYawInput(LookAroundVector.X * TurnScaleFactor);
	const float LookUpScaleFactor = CurrentAimSpeed * VerticalAimSensitivity;
	AddControllerPitchInput(LookAroundVector.Y * LookUpScaleFactor);

	
}

//move the camera in and out to deal with ADS
void APlayerCharacter::UpdateCameraBoomLength(float DeltaTime)
{
	if (CameraBoomCurrentLength != CameraBoomTargetLength)
	{
		if (CameraBoomCurrentLength < CameraBoomTargetLength)
		{
			if (CameraBoomTargetLength - (CameraZoomSpeed * DeltaTime) < CameraBoomCurrentLength)
			{
				CameraBoomCurrentLength = CameraBoomTargetLength;
			}
			else
			{
				CameraBoomCurrentLength += CameraZoomSpeed * DeltaTime;
			}
		}
		else
		{
			if (CameraBoomTargetLength + (CameraZoomSpeed * DeltaTime) > CameraBoomCurrentLength)
			{
				CameraBoomCurrentLength = CameraBoomTargetLength;
			}
			else
			{
				CameraBoomCurrentLength -= CameraZoomSpeed * DeltaTime;
			}
		}
	}
	CameraBoom->TargetArmLength = CameraBoomCurrentLength;
}

void APlayerCharacter::JumpingAction()
{
	APlayerCharacter::Jump();
	MyWeapon->PlayerJumped();
	
}

void APlayerCharacter::AimDownSightStart(const FInputActionValue& Value)
{

	CameraBoomTargetLength = CameraBoomZoomLength;
	CurrentAimSpeed = ADSAimSensitivity;

	CurrentlyADSing = true;
	SetStanceBasedVars();

	//if (GEngine)
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("ads start"));

}

void APlayerCharacter::AimDownSightEnd(const FInputActionValue& Value)
{

	CameraBoomTargetLength = CameraBoomBaseLength;
	CurrentAimSpeed = BaseAimSensitivity;

	CurrentlyADSing = false;
	SetStanceBasedVars();

	//if (GEngine)
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("ads end"));

}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateCameraBoomLength(DeltaTime);

	UpdateWeapon();

	GetInteractTarget();
}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);
		EnhancedInputComponent->BindAction(LookAroundAction, ETriggerEvent::Triggered, this, &APlayerCharacter::LookAround);

		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &APlayerCharacter::JumpingAction);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &APlayerCharacter::StopJumping);

		EnhancedInputComponent->BindAction(AdsAction, ETriggerEvent::Started, this, &APlayerCharacter::AimDownSightStart);
		EnhancedInputComponent->BindAction(AdsAction, ETriggerEvent::Completed, this, &APlayerCharacter::AimDownSightEnd);

		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &APlayerCharacter::FireWeapon);
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &APlayerCharacter::EndFireWeapon);

		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Interact);
	}
}

//set variables based on our stance, such as ADS or crouch
void APlayerCharacter::SetStanceBasedVars() 
{
	float tempSpeed = BaseMovementSpeed;
	if (CurrentlyADSing) { tempSpeed *= ADSSpeedMultiplier; }
	if (CurrentlyCrouching) { tempSpeed *= CrouchSpeedMultiplier; }

	CurrentMoveSpeed = tempSpeed;
	if (MyWeapon != NULL) {
		MyWeapon->SetStances(CurrentlyADSing, CurrentlyCrouching);
	}
}

void APlayerCharacter::EquipWeapon(ABaseWeapon* Weapon)
{
	FVector3d WeaponPosition;

	WeaponPosition = GetActorForwardVector() * WeaponAttachPoint.X;
	WeaponPosition += GetActorUpVector() * WeaponAttachPoint.Z;
	WeaponPosition += GetActorRightVector() * WeaponAttachPoint.Y;

	if (MyWeapon != NULL) 
	{
		PlayerDropWeapon();
	}
	if (Weapon == NULL) 
	{
		//if (GEngine)
			//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("Assigned a NULL weapon, equipping default"));		

		MyWeapon = GetWorld()->SpawnActor<ABaseWeapon>(DefaultWeapon, WeaponPosition, GetActorRotation());
	}
	else
	{
		MyWeapon = Weapon;
	}
	MyWeapon->SetActorLocation(WeaponPosition);

	MyWeapon->Equip();
	MyWeapon->AttachToComponent(this->GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, FName("Right Weapon Socket"));
	UpdateWeapon();
}

void APlayerCharacter::FireWeapon()
{
	MyWeapon->FireWeapon();
	//if (GEngine)
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("Start firing weapon"));

}

void APlayerCharacter::EndFireWeapon()
{
	MyWeapon->EndFireWeapon();
	//if (GEngine)
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("Stop Firing Weapon"));
}

void APlayerCharacter::UpdateWeapon()
{
	if(MyWeapon != NULL)
	{
		//get the camera position and forward to do a raycast to find what the player is aiming at
		FVector3d CamPosition = PlayerCamera->GetComponentTransform().GetLocation();
		FVector3d CamForward = PlayerCamera->GetForwardVector();
		FVector3d RayCastEnd = CamPosition + (CamForward * 10000);
		FHitResult Hit;

		if (GetWorld())
		{
			//raycast from the camera to find what we are actually aiming at with the camera and point the weapon at that
			bool DidHit = GetWorld()->LineTraceSingleByChannel(Hit, CamPosition, RayCastEnd, ECC_Visibility, FCollisionQueryParams(), FCollisionResponseParams());
			//DrawDebugLine(GetWorld(), CamPosition, RayCastEnd, FColor::Red, false, 15.0f, 0.0f, 2.0f);

			if (DidHit)
			{
					MyWeapon->UpdateAim(Hit.ImpactPoint);
			}
			else
			{
					MyWeapon->UpdateAim(CamForward * 1000 + MyWeapon->GetActorLocation());
			}
		}
	}
}

void APlayerCharacter::PlayerDropWeapon()
{	
	MyWeapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	//MyWeapon->SetActorLocation(MyWeapon->GetActorLocation() + (GetActorForwardVector() * 100));
	MyWeapon->DropWeapon();
}

void APlayerCharacter::GetInteractTarget()
{
	FVector3d CamPosition = PlayerCamera->GetComponentTransform().GetLocation();
	FVector3d CamForward = PlayerCamera->GetForwardVector();
	FVector3d RayCastEnd = CamPosition + (CamForward * InteractDistance);

	if (GetWorld())
	{
		FHitResult Hit;
		
		bool DidHit = GetWorld()->LineTraceSingleByChannel(Hit, CamPosition, RayCastEnd, ECC_GameTraceChannel17, FCollisionQueryParams(), FCollisionResponseParams());
		//DrawDebugLine(GetWorld(), CamPosition, RayCastEnd, FColor::Red, false, 15.0f, 0.0f, 2.0f);
		
		if(DidHit) 
		{
			if (Hit.GetActor()->IsA(ABaseWeapon::StaticClass()))
			{
				ABaseWeapon* ThisWeapon = Cast<ABaseWeapon>(Hit.GetActor());
				if (ThisWeapon->CheckEquipStatus() == false)
				{
					CurrentInteractTarget = Hit.GetActor();
				}
			}
			else
			{
				CurrentInteractTarget = NULL;
			}
		}
		else 
		{
			CurrentInteractTarget = NULL;
		}
	}

	if (CurrentInteractTarget != NULL)
	{
		if (GEngine)
			GEngine->AddOnScreenDebugMessage(1, 0.01f, FColor::Yellow, (TEXT("Current Interact Target: %s"), CurrentInteractTarget->GetActorNameOrLabel()));
	}
}

void APlayerCharacter::Interact()
{
	if (CurrentInteractTarget != NULL)
	{
		if (CurrentInteractTarget->IsA(ABaseWeapon::StaticClass()))
		{
			EquipWeapon(Cast<ABaseWeapon>(CurrentInteractTarget));
		}
	}
}



