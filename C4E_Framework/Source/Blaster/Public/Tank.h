// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inputable.h"
#include "Interactables.h"
#include "TankShot.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Character.h"
#include "Tank.generated.h"

class ATank;
class UHealthComponent;
class UCameraComponent;
class USpringArmComponent;
class UCascadeParticleSystemComponent;
class ATankShot;


UCLASS(Abstract)
class BLASTER_API ATank : public ACharacter, public IInputable, public IInteractables
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHealthUpdatedSignature,float, HealthRatio);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUpdateAmmoCounter, int, CurrentAmmo);
public:
	// Sets default values for this character's properties
	ATank();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	virtual void IMove_Implementation(float InputValue) override;
	virtual void ITurn_Implementation(float InputValue) override;
	virtual void IPrimaryAction_Implementation(bool bPressed) override;
	
	UPROPERTY()
	FHealthUpdatedSignature OnHealthUpdated;
	UPROPERTY()
	FUpdateAmmoCounter OnUpdateAmmoCounter;
	
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void CreateHUD();
	
	UFUNCTION(Blueprintable, BlueprintNativeEvent)
	void SetRespawnPoint();
	
	
	UFUNCTION(Blueprintable, BlueprintNativeEvent)
	void TankDestroyed( AController* Inst, AActor* Cause);
	
	UFUNCTION(Blueprintable, BlueprintNativeEvent)
	void Respawn();
	
	UFUNCTION(Blueprintable, BlueprintNativeEvent)
	void FireProjectile(UArrowComponent* FirePoint, bool Gun01);
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TObjectPtr<UParticleSystem> TankDeath; 
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TObjectPtr<UParticleSystem> ShotBase; 
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ATankShot> TankShot;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UCurveFloat> RecoilCurve;
	
	UFUNCTION()
	void FireAmmoCount();
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	int CurrentAmmoCount;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	int MaxAmmoCount;
	
private:
	
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UArrowComponent> RotTracks;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Plane;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Track01;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCascadeParticleSystemComponent> Treads;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Track02;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCascadeParticleSystemComponent> Treads1;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USpringArmComponent> SpringArm ;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCameraComponent> Camera;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> TCore01;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> TGun01;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> TGun02;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UArrowComponent> W1;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UArrowComponent> W2;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UArrowComponent> W3;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UArrowComponent> W4;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UHealthComponent> HealthComponent;
		
	UPROPERTY()
	TObjectPtr<UTimelineComponent> Gun1Recoil;
	
	UPROPERTY()
	TObjectPtr<UTimelineComponent> Gun2Recoil;
	
	UFUNCTION()
	void Gun1Tick(float value);

	UFUNCTION()
	void Gun2Tick (float value);

	void ResetFire();
	
	ETraceTypeQuery TraceType;
	float Health = 50.0f;
	FVector RestartPoint;
	float RespawnTime = 2.0f;
	FTimerHandle RespawnTimerHandle;
	bool bHasFired = false;	
	int CurrentTurret = 0;
	FOnTimelineFloat OnGun1Update;
	FOnTimelineFloat OnGun2Update;
	
	FTimerHandle ResetFireDelay;


	UFUNCTION()
	void HealthChangedHandler(bool bPostitive, float newHealth, float healthData, float healthRatio);
	

	

	UPROPERTY()
	bool CanFire = true;
};
