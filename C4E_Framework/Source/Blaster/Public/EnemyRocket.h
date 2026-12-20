// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseEnemyTurret.h"
#include "EnemyRocket.generated.h"

UCLASS()
class BLASTER_API AEnemyRocket : public ABaseEnemyTurret
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEnemyRocket();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void TurretFire() override;
	

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Rig01;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> TurretPod1;	
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UArrowComponent> Arrow ;	
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Rig02;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> TurretPod2;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UArrowComponent> Arrow1 ;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UTimelineComponent> GunShake;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UTimelineComponent> RocketShake;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UTimelineComponent> RocketShake1;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCurveFloat> GunShakeCurve;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCurveFloat> RocketShakeCurve;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> RocketAmmo;
	
	
	UFUNCTION()
	void MachineGunShake();
	
	UFUNCTION()
	void MachinGunShakeTick(float TurretMovement);
	
	UPROPERTY()
	FOnTimelineFloat GunShakeUpdate;
	
	bool Point;
	
	UPROPERTY()
	FOnTimelineFloat RocketShakeUpdate; 
	
	UPROPERTY()
	FOnTimelineFloat RocketShakeUpdate1; 
	
	UFUNCTION()
	void RocketShakeTick(float TurretMovement);
	
	UFUNCTION()
	void RocketShakeTick1(float TurretMovement);
	
	
	
	
};
