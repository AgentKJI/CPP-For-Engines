// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseGameRule.h"
#include "TimerGameRule.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTimerCompleted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTimerStarted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTimerTicked,float, TimeRemaining);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UTimerGameRule : public UBaseGameRule
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UTimerGameRule();


public:

	UPROPERTY()
	float TimerLength = 60.0f;
	
	FTimerStarted OnTimerStarted;
	
	FTimerTicked OnTimerTicked;
	
	FTimerCompleted OnTimerCompleted;
private: 
	virtual void InitRule_Implementation(int ID) override;
	
	UFUNCTION()
	void TimerEnded();
	
	UFUNCTION()
	void TimerCheck();
	
	FTimerHandle Timer;
	
	FTimerHandle TimerCheckTimer;
	

	
	UFUNCTION()
	void AddToTimer(float SecondsToAdd);
	
	UFUNCTION()
	void DeductFromTimer(float SecondsToRemove);
	
	
	
	
	

};
