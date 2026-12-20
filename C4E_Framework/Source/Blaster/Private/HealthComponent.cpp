// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"


// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{

}


float UHealthComponent::GetCurrentHealth_Implementation()
{
	return CurrentHealth;
}

void UHealthComponent::CheckDeath_Implementation(AController* instigator, AActor* causer)
{
	if (CurrentHealth<=0.0f)
	{
		bIsDead = true;
		OnDeath.Broadcast(instigator, causer);		
	}
	
}

bool UHealthComponent::IsDead_Implementation()
{
	return bIsDead;
}



void UHealthComponent::ApplyDamage_Implementation(AActor* DamagedActor, float Damage,
	const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser)
{
	if (bIsDead || bIsInvulnerable)
	{
		return;
	}
	else
	{
		CurrentHealth = FMath::Clamp(CurrentHealth-Damage,0.0f, MaxHealth);
		OnHealthModified.Broadcast(CurrentHealth > 0.0f, CurrentHealth, Damage, CurrentHealth / MaxHealth);
		CheckDeath(InstigatedBy, DamageCauser);
	}
}

void UHealthComponent::ResetHealth_Implementation()
{
	CurrentHealth = MaxHealth;
	bIsDead = false;
	bIsInvulnerable = false;
	OnHealthModified.Broadcast(false, CurrentHealth, 0,1);
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	GetOwner()->OnTakeAnyDamage.AddUniqueDynamic(this, &UHealthComponent::ApplyDamage);
	

}


