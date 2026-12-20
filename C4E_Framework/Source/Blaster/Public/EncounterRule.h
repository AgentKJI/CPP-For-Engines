// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseGameRule.h"
#include "EncounterManager.h"
#include "EncounterRule.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UEncounterRule : public UBaseGameRule
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UEncounterRule();

	
private:
	virtual void InitRule_Implementation(int ID) override;
	
	UFUNCTION()
	virtual void CompleteRule_Implementation() override;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<AEncounterManager> EncounterManager;

};
