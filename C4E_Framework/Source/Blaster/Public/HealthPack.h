// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Tank.h"
#include "GameFramework/Actor.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "HealthPack.generated.h"

class USphereComponent;

UCLASS()
class BLASTER_API AHealthPack : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AHealthPack();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	

private:
	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> SphereComponent;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Base;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> HandlePost1;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> HandlePost2;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> HandleBar;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> RedCross1;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> RedCross2;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> RedCross3;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> RedCross4;
	UPROPERTY(EditAnywhere)
	TObjectPtr<URotatingMovementComponent> RotatingMovementComponent;
	
	UFUNCTION()
	void Overlapped(UPrimitiveComponent* OverlappedActor, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
		bool bFromSweep, const FHitResult& SweepResult);
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<ATank> TankClass;
	UPROPERTY()
	UHealthComponent* HealthComponent;
	UPROPERTY()
	bool isDone = false;
	UPROPERTY(EditAnywhere)
	float HealthPackValue;
};
