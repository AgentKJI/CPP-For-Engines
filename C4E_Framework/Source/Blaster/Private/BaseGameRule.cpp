// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseGameRule.h"


// Sets default values for this component's properties
UBaseGameRule::UBaseGameRule()
{

}

void UBaseGameRule::InitRule_Implementation(int ID)
{
  RuleID = ID;
}

void UBaseGameRule::UpdateRuleConditions_Implementation()
{
}

void UBaseGameRule::CompleteRule_Implementation()
{
  
  RuleComplete.Broadcast(RuleID, Completed);
  
}



