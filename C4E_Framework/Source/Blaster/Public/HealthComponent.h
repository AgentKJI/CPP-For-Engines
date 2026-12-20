// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FHealthModifiedSignature, bool,
		bPositive, float,newHealth, float, healthDelta, float, healthRatio);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDeathModifiedSignature, AController*,instigator, AActor*, causer);

UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

	
public:
	// Sets default values for this component's properties
	UHealthComponent();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsDead = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentHealth = 0.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsInvulnerable = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth = 50.0f;
	
	UFUNCTION(Blueprintable,BlueprintNativeEvent, Category = Health)
	bool IsDead();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Health)
	float GetCurrentHealth();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Health)
	void CheckDeath(AController* instigator, AActor* causer);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Health)
	void ApplyDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, 
		class AController* InstigatedBy, AActor* DamageCauser);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Health)
	void ResetHealth();

	UPROPERTY(BlueprintCallable, BlueprintAssignable);
	FHealthModifiedSignature OnHealthModified;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable);
	FDeathModifiedSignature OnDeath;
	
	
	
	
	
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
};
