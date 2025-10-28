// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "RiceBall.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"

// Sets default values
ARiceBall::ARiceBall()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	CollisionSphere->SetupAttachment(RootComponent);
	CollisionSphere->SetSphereRadius(100.0f);

	CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &ARiceBall::OnOverlapBegin);
	ProjectileComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectil Component"));

	lifetimeDelay = 7.0f;
}

// Called when the game starts or when spawned
void ARiceBall::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorld()->GetTimerManager().SetTimer(MyTimerHandle, this, &ARiceBall::TimeoutDestroy, lifetimeDelay, false);
}

// Called every frame
void ARiceBall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FQuat QuatRotation = FQuat(FRotator(rotateSpeed * (-1), 0, 0));
	AddActorLocalRotation(QuatRotation, false, 0, ETeleportType::None);
}

void ARiceBall::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
}

void ARiceBall::TimeoutDestroy()
{
	Destroy();
}

ARiceBall* ARiceBall::Clone() const
{
	//Assign all the variables you want for the clone
	FVector Location = GetActorLocation() + GetActorForwardVector() * 50.0f;
	FRotator Rotation = GetActorRotation();
	FActorSpawnParameters SpawnInfo;
	ARiceBall* RiceBallClone = GetWorld()->SpawnActor<ARiceBall>(BP_RiceBall, Location, Rotation, SpawnInfo);

	RiceBallClone->speed = speed;
	RiceBallClone->rotateSpeed = rotateSpeed;
	RiceBallClone->lifetimeDelay = lifetimeDelay;

	UE_LOG(LogTemp, Warning, TEXT("Cloning Riceball"));
	return RiceBallClone;
}

