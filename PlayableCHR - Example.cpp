#pragma once

#include "PlayableCHR.h"
#include "RiceBall.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include <Kismet/GameplayStatics.h>
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

APlayableCHR::APlayableCHR()
{
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationYaw = true;

	shootCooldown = 0.5f;
}

void APlayableCHR::BeginPlay()
{
	Super::BeginPlay();
	
}

void APlayableCHR::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FRotator Rotation = GetActorRotation();
	Rotation.Yaw += 30.f * DeltaTime;
	SetActorRotation(Rotation);
}

void APlayableCHR::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("Turn", this, &APlayableCHR::RotatePlayer);
	if (canShoot) {
		PlayerInputComponent->BindAction("ShootRiceBall", IE_Pressed, this, &APlayableCHR::ShootRiceBall);
	}
}

void APlayableCHR::RotatePlayer(float Rate)
{
	AddControllerYawInput(Rate);
}

void APlayableCHR::ShootRiceBall()
{
	FVector Location = GetActorLocation() + GetActorForwardVector() * 50.0f;
	FRotator Rotation = GetActorRotation();
	FActorSpawnParameters SpawnInfo;
	if (canShoot)
	{
		//Creates the original rice ball
		ARiceBall* RiceBall = GetWorld()->SpawnActor<ARiceBall>(BP_RiceBall, Location, Rotation, SpawnInfo);

		//If the rice ball exists, then it will create its clone
		if (RiceBall)
		{
			ARiceBall* RiceBallClone = RiceBall->Clone();
		}

		//GetWorld()->SpawnActor<ARiceBall>(BP_RiceBall, Location, Rotation, SpawnInfo);
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ShootProjectile, Location, Rotation);
		canShoot = false;
		GetWorld()->GetTimerManager().SetTimer(MyTimerHandle, this, &APlayableCHR::ShootTimeout, shootCooldown, false);
		UE_LOG(LogTemp, Warning, TEXT("Created the rice balls"));
	}
}

void APlayableCHR::ShootTimeout()
{
	canShoot = true;
}
