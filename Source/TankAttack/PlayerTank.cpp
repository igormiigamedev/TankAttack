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
	PlayerControllerRef = Cast<APlayerController>(GetController());
	if (PlayerControllerRef)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerControllerRef->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMapping, 0);
		}
	}
}

void APlayerTank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// Logic for using the mouse as a crosshair
	/*
	if (PlayerControllerRef) {
		FHitResult HitResult;
		PlayerControllerRef->GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, HitResult);
		
		DrawDebugSphere(
			GetWorld(),
			HitResult.ImpactPoint,
			25.f,
			12,
			FColor::Red,
			false,
			-1.f);
	}
	*/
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
		MoveAtDirection(DirectionMovementVector);
		RotateMeshAtDirection(DirectionMovementVector, BaseMesh);
	}
}

void APlayerTank::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	LookAxisVector.Y = -1 * LookAxisVector.Y; // For some reason I had to negate Y to get the rotation right

	RotateMeshAtDirection(LookAxisVector, TurretMesh);	
	DrawCrosshair(); //Draw Line Trace
}

void APlayerTank::DrawCrosshair() 
{
	if (PlayerControllerRef) {
		FHitResult HitResult;

		FVector ForwardVector = TurretMesh->GetForwardVector();
		FVector EndTrace = GetActorLocation() + (ForwardVector * MaxTraceDistance);
		//FVector StartTrace = GetActorLocation() + (ForwardVector * 400);

		FCollisionQueryParams CollisionParams;
		CollisionParams.AddIgnoredActor(this); // Ignore own player to avoid collisions with self

		// Configure the collision shape for the line trace
		FCollisionShape CollisionShape;
		CollisionShape.ShapeType = ECollisionShape::Sphere; // Use a sphere for broader detection
		CollisionShape.SetSphere(TraceRadius); // Sets the detection sphere radius

		//bool bHitSomething = GetWorld()->LineTraceSingleByChannel(HitResult, GetActorLocation(), EndTrace, ECC_Visibility, CollisionParams);
		bool bHitSomething = GetWorld()->SweepSingleByChannel(HitResult, GetActorLocation(), EndTrace, FQuat::Identity, ECC_Visibility, CollisionShape, CollisionParams);

		// Draw a debug line for visualization
		DrawDebugLine(GetWorld(), GetActorLocation(), HitResult.ImpactPoint, FColor::Red, false, -1.f, 0, 10.f);
		DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 25.f, 12, FColor::Red, false, -1.f);
	}
}

void APlayerTank::MoveAtDirection(FVector2D DirectionMovementVector)
{
	float SpeedCombo = speed * UGameplayStatics::GetWorldDeltaSeconds(this);
	FVector DeltaLocation(0.f);

	DeltaLocation.Y = (DirectionMovementVector.X * SpeedCombo);
	DeltaLocation.X = (DirectionMovementVector.Y * SpeedCombo);

	AddActorLocalOffset(DeltaLocation, true);
}

void APlayerTank::RotateMeshAtDirection(FVector2D DirectionVector, UStaticMeshComponent* MeshToRotate)
{
	FVector targetVector = FVector(DirectionVector.Y, DirectionVector.X, 0); // For some reason I had to swap Y with X
	FRotator DesiredRotation = FRotationMatrix::MakeFromX(targetVector).Rotator();

	MeshToRotate->SetWorldRotation(DesiredRotation);
	//UE_LOG(LogTemp, Warning, TEXT("Value: X: %f , Y: %f"), targetVector.X, targetVector.Y);
}

