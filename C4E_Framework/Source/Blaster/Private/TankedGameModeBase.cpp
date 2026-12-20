// Fill out your copyright notice in the Description page of Project Settings.


#include "TankedGameModeBase.h"
#include "BaseGameRule.h"
#include "Kismet/KismetSystemLibrary.h"

void ATankedGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	
	RegisterGameRules();
	if (ActiveRules.IsEmpty())
	{
		return;
	}
	for (int i = 0; i < ActiveRules.Num(); i++)
	{
		ActiveRules[i]->InitRule(i);
		ActiveRules[i]->RuleComplete.AddUniqueDynamic(this, &ATankedGameModeBase::OnRuleCompleted); // in tutorial, it said OnRuleComplete 
		
	}
	CreateUIElementsForRules();
}

void ATankedGameModeBase::OnEndTimerComplete_Implementation()
{
	GetWorld()->GetTimerManager().ClearTimer(EndGameTimerHandle);
	
	UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, true);
}

void ATankedGameModeBase::OnRuleCompleted_Implementation(int RuleID, bool bSuccessful)
{
	
	if (CheckRules(RuleID, bSuccessful))
	{
		EndGame();
	}
}

void ATankedGameModeBase::EndGame_Implementation()
{
	GetWorld()->GetTimerManager().SetTimer(EndGameTimerHandle, this,
		&ATankedGameModeBase::OnEndTimerComplete, 1.0f, false);
}

void ATankedGameModeBase::RegisterGameRules_Implementation()
{
	//overide in blueprint
}

bool ATankedGameModeBase::CheckRules_Implementation(int RuleID, bool bSuccessful)
{
	if (bSuccessful )
	{
		if (ActiveRules[RuleID]->MajorRule)
		{
			return true;
		}
		else
		{
			for (int i = 0; i < ActiveRules.Num(); i++)
			{
				if (ActiveRules[i]->Completed == false)
				{
					return false;
				}
			}
			return true;
		}
	}
	return false;
}

void ATankedGameModeBase::CreateUIElementsForRules_Implementation()
{
		// overide in blueprint
}