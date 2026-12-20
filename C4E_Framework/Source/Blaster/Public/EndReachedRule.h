// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseGameRule.h"
#include "EndReachedRule.generated.h"


class AEncounterManager;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UEndReachedRule : public UBaseGameRule
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UEndReachedRule();

private:
	
	virtual void InitRule_Implementation(int ID) override;
	
	UFUNCTION()
	void OnEndReached();
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<AEncounterManager> EncounterManager;
};
