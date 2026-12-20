// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "TankShot.generated.h"

class USphereComponent;

UCLASS(Abstract)
class BLASTER_API ATankShot : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ATankShot();
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	

public:
	UFUNCTION(BlueprintCallable)
	void ComponentOverlapHandler( UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	
	
private:
	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> SphereCollider;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> StaticMesh;
	
	UPROPERTY(EditAnywhere)
	UProjectileMovementComponent* ProjectileMovement;
	
	UFUNCTION()
	void KillShot();
	
	FTimerHandle TimerHandle;
	
	UPROPERTY(EditAnywhere)
	UParticleSystem* Shot;	
	
	UPROPERTY(EditAnywhere)
	UParticleSystem* Explosion;
	
	bool ApplyDamageDone = false;
	
	
};
