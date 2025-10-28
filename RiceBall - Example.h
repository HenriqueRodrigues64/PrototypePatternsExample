// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "RiceBall.generated.h"

UCLASS()
class LETSUMOCOOK_API ARiceBall : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARiceBall();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float speed = 50;
	float rotateSpeed = 20;
	FTimerHandle MyTimerHandle;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float lifetimeDelay;

	// Collision component for overlap detection
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* CollisionSphere;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RiceBall")
	TSubclassOf<ARiceBall> BP_RiceBall;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void TimeoutDestroy();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere)
	class UProjectileMovementComponent* ProjectileComponent;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	//Define the clone class
	ARiceBall* Clone() const;
};
