// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterRule.h"

#include "EncounterManager.h"
#include "Kismet/GameplayStatics.h"


// Sets default values for this component's properties
UEncounterRule::UEncounterRule()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts


// Called every frame

void UEncounterRule::InitRule_Implementation(int ID)
{
	Super::InitRule_Implementation(ID);
	
	AActor* EncounterManagerObjectREF  = UGameplayStatics::GetActorOfClass(this,EncounterManager );
	AEncounterManager* EncounterManagerREF = Cast<AEncounterManager>(EncounterManagerObjectREF); 
	if (EncounterManagerREF)
	{
		EncounterManagerREF->EncountersCompleted.AddDynamic(this, &UEncounterRule::CompleteRule_Implementation);
	}
}

void UEncounterRule::CompleteRule_Implementation()
{
	Super::CompleteRule_Implementation();

	Completed = true;
	RuleComplete.Broadcast(RuleID,Completed);

	
}

