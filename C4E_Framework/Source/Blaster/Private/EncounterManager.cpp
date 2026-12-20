// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterManager.h"

#include "Interactables.h"
#include "Tank.h"
#include "TargetComponent.h"
#include "Interactables.h"
#include "Engine/TriggerBase.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values
AEncounterManager::AEncounterManager()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AEncounterManager::BeginPlay()
{
	Super::BeginPlay();
	TArray<TObjectPtr<AActor>> Keys;
	EncounteredTriggers.GetKeys(Keys);
	for (int i = 0; i < Keys.Num(); i++)
	{
		Keys[i]->OnActorBeginOverlap.AddDynamic(this,&AEncounterManager::OnEncounterTriggered); 
		// don't know why this doesn't work
	}
}



void AEncounterManager::OnTargetDestroyed()
{
	CurrentTargetCount-=1;
	if (CurrentTargetCount <= 0)
	{
		EncounterCompleted();
	}
	else
	{
		TargetCountUpdated.Broadcast(CurrentTargetCount);
	}
	
}

void AEncounterManager::ActivateEncounter(int32 EncounterID)
{
	if (!CompletedEncounters.Contains(EncounterID))
	{
		for (int i = 0; i < LevelEncounters.Num(); i++)
		{
			if (i == EncounterID)
			{
				TargetEncounter = LevelEncounters[i];
				break;
			}
		}
		if (TargetEncounter.EncounterID >= 0)
		{
			for (int j = 0; j < TargetEncounter.EncounterActors.Num(); j++)
			{
				if (!TargetEncounter.EncounterActors.IsValidIndex(j))
				{
					continue;
				}

				TObjectPtr<AActor> Actor = TargetEncounter.EncounterActors[j];
				UTargetComponent* targetComponent = Actor ? Actor->FindComponentByClass<UTargetComponent>() : nullptr;
			
				if (targetComponent)
				{
					targetComponent->OnTargetDestroyed.AddDynamic(this, &AEncounterManager::OnTargetDestroyed);
					CurrentTargetCount++;
					targetComponent->ActivateTarget();
				}
			}
		
			UE_LOG(LogTemp, Warning, TEXT("ENCOUNTER STARTED"));
			EncounterStarted.Broadcast(CurrentTargetCount);
			
			for (int i = 0; i < TargetEncounter.StartInteractors.Num(); i++)
			{
				if (!TargetEncounter.StartInteractors.IsValidIndex(i))
				{
					continue;
				}
				IInteractables::Execute_IInteract(TargetEncounter.StartInteractors[i],nullptr);
			}
/*
			for (auto Element : TargetEncounter.EncounterActors)
			{
				if (!Element)
				{
					continue;
				}
				
				
			}
			*/

		}
		
	}
}

void AEncounterManager::EnableTarget(AActor* TargetActor)
{
	TargetActor->SetActorTickEnabled(true);
	TargetActor->SetActorHiddenInGame(false);
}

void AEncounterManager::DisableTarget(AActor* TargetActor)
{
	TargetActor->SetActorTickEnabled(false);
	TargetActor->SetActorHiddenInGame(true);
}


void AEncounterManager::EncounterCompleted()
{
	CurrentTargetCount = 0;
	CompletedEncounters.Add(TargetEncounter.EncounterID);
	EncounterEnded.Broadcast();
	for (int i = 0; i < TargetEncounter.EndInteractors.Num(); i++)
	{
		AActor* EndInteractor = TargetEncounter.EndInteractors[i];
		IInteractables::Execute_IInteract(EndInteractor, nullptr);
	}
	TargetEncounter.EncounterID = -1;
	if (LevelEncounters.Num() == CompletedEncounters.Num())
	{
		EncountersCompleted.Broadcast();
	}
	
	
}
void AEncounterManager::OnEncounterTriggered(AActor* OverlappedActor, AActor* OtherActor)
{
	if (!OtherActor->IsA(ATank::StaticClass()))
	{
		return;
	}
	int32* encounterID = EncounteredTriggers.Find(OverlappedActor);
	if (encounterID)
	{
		ActivateEncounter(*encounterID);
	}
	OverlappedActor->SetActorEnableCollision(false);
	
	
}
