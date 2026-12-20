// Fill out your copyright notice in the Description page of Project Settings.


#include "TimerGameRule.h"

#include "Kismet/KismetSystemLibrary.h"


// Sets default values for this component's properties
UTimerGameRule::UTimerGameRule()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


void UTimerGameRule::InitRule_Implementation(int ID)
{
	Super::InitRule_Implementation(ID);
	
	GetWorld()->GetTimerManager().SetTimer(Timer, this, &UTimerGameRule::TimerEnded, TimerLength);
	GetWorld()->GetTimerManager().SetTimer(TimerCheckTimer,this,&UTimerGameRule::TimerCheck, 1.0f ,true);	
	OnTimerStarted.Broadcast();
}

void UTimerGameRule::TimerEnded()
{
	UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle(this, Timer);
	OnTimerStarted.Broadcast();
	Completed = true;
	CompleteRule();
	
}

void UTimerGameRule::TimerCheck()
{
	float TimeLeft = UKismetSystemLibrary::K2_GetTimerRemainingTimeHandle(this, Timer);
	if (TimeLeft>0 )
	{
		OnTimerTicked.Broadcast(TimeLeft);
	}
}

void UTimerGameRule::AddToTimer(float SecondsToAdd)
{
	float TimeLeft = UKismetSystemLibrary::K2_GetTimerRemainingTimeHandle(this, Timer);
	if (TimeLeft>0 )
	{
		GetWorld()->GetTimerManager().SetTimer(Timer, this, &UTimerGameRule::TimerEnded, TimeLeft+SecondsToAdd);
	}
}

void UTimerGameRule::DeductFromTimer(float SecondsToRemove)
{
	float TimeLeft = UKismetSystemLibrary::K2_GetTimerRemainingTimeHandle(this, Timer);
	if (TimeLeft>0 )
	{
		GetWorld()->GetTimerManager().SetTimer(Timer, this, &UTimerGameRule::TimerEnded, TimeLeft-SecondsToRemove);
	}
}
