// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AmmoPack.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class URotatingMovementComponent;
class ATank;
UCLASS()
class BLASTER_API AAmmoPack : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AAmmoPack();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> SphereComponent;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Base;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Ammo1;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Ammo2;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Ammo3;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Ammo4;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Ammo5;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Ammo6;
	UPROPERTY(EditAnywhere)
	TObjectPtr<URotatingMovementComponent> RotatingMovementComponent;
	
	UFUNCTION()
	void Overlapped(UPrimitiveComponent* OverlappedActor, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
		bool bFromSweep, const FHitResult& SweepResult);
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<ATank> TankClass;
	
	UPROPERTY()
	bool isDone = false;
	UPROPERTY(EditAnywhere)
	float AmmoValue;
};
