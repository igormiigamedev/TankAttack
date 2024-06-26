// Fill out your copyright notice in the Description page of Project Settings.


#include "BasePawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include <Kismet/GameplayStatics.h>

// Sets default values
ABasePawn::ABasePawn()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule Collider"));
	RootComponent = CapsuleComp;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base Mesh"));
	BaseMesh->SetupAttachment(CapsuleComp);

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Turret Mesh"));
	TurretMesh->SetupAttachment(BaseMesh);

	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Spawn Point"));
	ProjectileSpawnPoint->SetupAttachment(TurretMesh);
}

// Called when the game starts or when spawned
void ABasePawn::BeginPlay()
{
	Super::BeginPlay();

}

void ABasePawn::RotateMeshAtDirection(FVector2D DirectionVector, UStaticMeshComponent* MeshToRotate)
{
	FVector targetVector = FVector(DirectionVector.X, DirectionVector.Y, 0); 
	FRotator DesiredRotation = FRotationMatrix::MakeFromX(targetVector).Rotator();

	//MeshToRotate->SetWorldRotation(DesiredRotation);
	MeshToRotate->SetWorldRotation(
		FMath::RInterpTo(
			MeshToRotate->GetComponentRotation(),
			DesiredRotation,
			UGameplayStatics::GetWorldDeltaSeconds(this),
			25.f)
	);
	//UE_LOG(LogTemp, Warning, TEXT("Value: X: %f , Y: %f"), targetVector.X, targetVector.Y);
}

void ABasePawn::Fire()
{
	UE_LOG(LogTemp, Warning, TEXT("Fire"));
	DrawDebugSphere(GetWorld(),ProjectileSpawnPoint->GetComponentLocation(), 25.f, 12, FColor::Red, false, 3.f);
}

// Called every frame
void ABasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

