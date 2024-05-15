// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "InputActionValue.h"
#include "PlayerTank.generated.h"

/**
 * 
 */

class UInputMappingContext;
class UInputAction;

UCLASS()
class TANKATTACK_API APlayerTank : public ABasePawn
{
	GENERATED_BODY()
	
public:
	APlayerTank();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	int MaxTraceDistance = 40000;
	//UPROPERTY(EditAnyWhere, BlueprintReadOnly, Category = "CrossHair Trace")
	float TraceRadius = 50.f;

private:
	APlayerController* PlayerControllerRef;

protected:
#pragma region /** Input */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enhanced Input")
	UInputMappingContext* InputMapping;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enhanced Input")
	UInputAction* MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enhanced Input")
	UInputAction* LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enhanced Input")
	UInputAction* blabla;

#pragma endregion
	virtual void BeginPlay();
	virtual void Tick(float DeltaTime);

	/** Called for movement input */
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void DrawCrosshair();
	void MoveAtDirection(FVector2D DirectionMovementVector);
	void RotateMeshAtDirection(FVector2D DirectionVector, UStaticMeshComponent* MeshToRotate);

};
