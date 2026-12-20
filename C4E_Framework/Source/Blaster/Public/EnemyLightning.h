// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseEnemyTurret.h"
#include "EnemyLightning.generated.h"

UCLASS()
class BLASTER_API AEnemyLightning : public ABaseEnemyTurret
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEnemyLightning();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void TurretFire() override;	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TObjectPtr<UCascadeParticleSystemComponent> LightningCharge1;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly) 
	TObjectPtr<UCascadeParticleSystemComponent> LightningCharge2;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	
private: 
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Rig02;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Rig01;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UTimelineComponent> GunShake; 
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCurveFloat> FireGunShake;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCurveFloat> FXBuildUpGunShake;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCurveFloat> TurretMoveGunShake;
	

	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UParticleSystem> LightningBlast;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UParticleSystem> LightningHit;
	
	UPROPERTY()
	TArray<AActor*> ActorsToIgnoreLightning;
	
	
	

	//virtual void Fire() override;
	
	UFUNCTION()
	void MachineGunShake();

	UFUNCTION()
	void MoveGunShakeTick(float value);
	
	UFUNCTION()
	void FXBuildUpTick(float value);

	UFUNCTION()
	void FIRETimeline();


	FOnTimelineFloat MoveGunShakeUpdate;
	FOnTimelineFloat FXBuildUpShakeUpdate;
	FOnTimelineEvent FIREUpdate;
	
	UPROPERTY()
	float TurretMovement;
	
	UPROPERTY()
	float FXBuildUP;

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	TArray<FHitResult> HitResults;
	
};
