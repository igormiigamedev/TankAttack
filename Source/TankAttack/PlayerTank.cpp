// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerTank.h"
#include "Engine/LocalPlayer.h"
#include "Kismet/GameplayStatics.h"
#include "Components/InputComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include <Kismet/KismetMathLibrary.h>


APlayerTank::APlayerTank()
{
}

void APlayerTank::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	//Add Input Mapping Context
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMapping, 0);
		}
	}
}

void APlayerTank::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerTank::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerTank::Look);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}

}

void APlayerTank::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D DirectionMovementVector = Value.Get<FVector2D>();
	DirectionMovementVector.Normalize();

	if (Controller != nullptr)
	{
		float SpeedCombo = speed * UGameplayStatics::GetWorldDeltaSeconds(this);
		FVector DeltaLocation (0.f);

		DeltaLocation.Y = (DirectionMovementVector.X * SpeedCombo);
		DeltaLocation.X = (DirectionMovementVector.Y * SpeedCombo);

		AddActorLocalOffset(DeltaLocation, true);
		//UE_LOG(LogTemp, Warning, TEXT("Value: X: %f , Y: %f"), DeltaLocation.X, DeltaLocation.Y);	
	}
}

void APlayerTank::Look(const FInputActionValue& Value)
{
	//No exemplo foi usado como Turn (A e D) e não look, rever

	FVector2D LookAxisVector = Value.Get<FVector2D>();
	FVector targetVector = FVector(-1*LookAxisVector.Y, LookAxisVector.X, 0); // For some reason I had to swap Y with X and negative the current x' to rotate it correctly
	FRotator DesiredRotation = FRotationMatrix::MakeFromX(targetVector).Rotator();

	TurretMesh->SetWorldRotation(DesiredRotation);
	
}
