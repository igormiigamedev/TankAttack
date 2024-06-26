// Fill out your copyright notice in the Description page of Project Settings.


#include "Tower.h"
#include "PlayerTank.h"
#include <Kismet/GameplayStatics.h>

void ATower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (PlayerTank)
	{
		float Distance = FVector::Dist(GetActorLocation(), PlayerTank->GetActorLocation());

		if (Distance <= FireRange)
		{
			FVector ToTarget = PlayerTank->GetActorLocation() - GetActorLocation();
			FVector2D LookAtDirection;
			LookAtDirection.X = ToTarget.X;
			LookAtDirection.Y = ToTarget.Y;

			RotateMeshAtDirection(LookAtDirection, TurretMesh);
		}
	}

}

void ATower::BeginPlay()
{
	Super::BeginPlay();

	PlayerTank = Cast<APlayerTank>(UGameplayStatics::GetPlayerPawn(this, 0));
}
