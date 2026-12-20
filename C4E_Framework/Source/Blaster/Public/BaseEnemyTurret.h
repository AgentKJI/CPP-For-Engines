

#pragma once
#include "HealthComponent.h"

#include "CoreMinimal.h"
#include "Tank.h"
#include "TargetComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Actor.h"
#include "Particles/ParticleSystem.h"
#include "BaseEnemyTurret.generated.h"

UCLASS(Abstract)
class BLASTER_API ABaseEnemyTurret : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABaseEnemyTurret();
		
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void SpawnChargeUp(float FXBuildUp);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere)
	float FireRate; 
	UPROPERTY(EditAnywhere)
	float Health;
	UPROPERTY(EditAnywhere)
	float MaxHP;
	UPROPERTY(EditAnywhere)
	float Range;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UParticleSystem> EnemyDeath;
		
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> TurretSpin;
	
	UFUNCTION()
	virtual void TurretFire();
	UPROPERTY()
	TArray<AActor*> ActorsToIgnore;
	UPROPERTY()
	AActor* TankREF;
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	UPROPERTY(EditAnywhere)
	TObjectPtr<UBoxComponent> BoxComponent;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Baseplate;

	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> DangerZone;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UHealthComponent> Health1;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UTargetComponent> Target1;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> SphereComponent;
	
	UFUNCTION()
	void TurretDestroyed(AController* inst,AActor* causer);
	
	UFUNCTION()
	void onBaseTurretTimerComplete();
	
	UFUNCTION()
	virtual void Fire();
	
	UFUNCTION()
	void InRange(UPrimitiveComponent* OverlappedActor, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
		bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OutOfRange(UPrimitiveComponent* OverlappedActor, AActor* OtherActor, UPrimitiveComponent* OtherComp,int32 OtherBodyIndex);
	
	
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<ATank> Tank;
	
	UPROPERTY()
	TArray<AActor*> OutActors;
	

	
	UPROPERTY()
	TArray<FHitResult> HitResults;	
	
	FTimerHandle TimerHandle;
	
	FTimerHandle ShootingHandle;
	
	UPROPERTY()
	bool bInRange;
	

	
};
