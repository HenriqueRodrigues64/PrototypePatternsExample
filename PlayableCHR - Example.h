// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RiceBall.h"
#include "GameFramework/Character.h"
#include "PlayableCHR.generated.h"

class UNiagaraSystem;
class ARiceBall;
UCLASS()
class LETSUMOCOOK_API APlayableCHR : public ACharacter
{
	GENERATED_BODY()

public:
	APlayableCHR();

	UPROPERTY(EditDefaultsOnly, Category = "ActorSpawning")
	TSubclassOf<ARiceBall> BP_RiceBall;


	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	bool canShoot = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float shootCooldown = 0;

	FTimerHandle MyTimerHandle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	UNiagaraSystem* ShootProjectile;



protected:
	virtual void BeginPlay() override;

	void RotatePlayer(float rate);
	void ShootRiceBall();
	void ShootTimeout();

	

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
