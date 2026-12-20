// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameStructs.h"
#include "GameFramework/Actor.h"
#include "EncounterManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEncounterStarted, int, TotalTargets);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTargetCountUpdated, int, TargetCount );

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEncounterEnded);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEncountersCompleted);





UCLASS()
class BLASTER_API AEncounterManager : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEncounterManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame

	UFUNCTION()
	void OnTargetDestroyed();
	
	
	void EncounterCompleted();
	
	UFUNCTION()
	void OnEncounterTriggered(AActor* OverlappedActor, AActor* OtherActor);
	
	UPROPERTY()
	
	FEncounterStarted EncounterStarted;

	UPROPERTY()
	
	FTargetCountUpdated TargetCountUpdated;
	UPROPERTY()

	FEncounterEnded EncounterEnded;
	UPROPERTY()
	
	FEncountersCompleted EncountersCompleted;
	
private:
	
	void ActivateEncounter(int EncounterID);

	UFUNCTION()
	void EnableTarget(AActor* TargetActor);
	UFUNCTION()
	void DisableTarget(AActor* TargetActor);

	
	
	UPROPERTY(EditAnywhere)
	TMap<int32, FEncounter> LevelEncounters;
	UPROPERTY(EditAnywhere)
	TMap<TObjectPtr<AActor>, int32> EncounteredTriggers;
	
	TArray<int32> CompletedEncounters;
	FEncounter TargetEncounter;
	int32 CurrentTargetCount;
	
	
	
};
