// Fill out your copyright notice in the Description page of Project Settings.


#include "EndReachedRule.h"
#include "EndPoint.h"
#include "EncounterRule.h"
#include "Kismet/GameplayStatics.h"


// Sets default values for this component's properties
UEndReachedRule::UEndReachedRule()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}




void UEndReachedRule::InitRule_Implementation(int ID)
{
	Super::InitRule_Implementation(ID);
	
	AEndPoint* EndPointREF = Cast<AEndPoint>(UGameplayStatics::GetActorOfClass(this, AEndPoint::StaticClass()));
	if (EndPointREF)
	{
		EndPointREF->EndReached.AddDynamic(this, &UEndReachedRule::OnEndReached);
	}
}

void UEndReachedRule::OnEndReached()
{
		UE_LOG(LogTemp, Warning, TEXT("WOAHHH WHAT THE HELLL"));
	
	UBaseGameRule::Completed = true;
	UBaseGameRule::CompleteRule();
}



