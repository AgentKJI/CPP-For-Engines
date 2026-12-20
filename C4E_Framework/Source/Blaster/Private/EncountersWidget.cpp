// Fill out your copyright notice in the Description page of Project Settings.


#include "EncountersWidget.h"

#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#define LOCTEXT_NAMESPACE "EncounterWidget"

void UEncountersWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (AActor* EncounterManagerREF = UGameplayStatics::GetActorOfClass(this, AEncounterManager::StaticClass()))
	{
		EncounterManager = Cast<AEncounterManager>(EncounterManagerREF);
		if (EncounterManager)
		{
			EncounterManager->EncounterStarted.AddDynamic(this, &UEncountersWidget::OnEncounterStarted);
			EncounterManager->EncounterEnded.AddDynamic(this,&UEncountersWidget::OnEncounterEnded);
			EncounterManager->TargetCountUpdated.AddDynamic(this, &UEncountersWidget::OnTargetCountUpdated);
			
		}
			
	}
	
}

void UEncountersWidget::OnEncounterStarted(int TotalTargetsINC)
{
	TotalTargets = TotalTargetsINC;
	int current = TotalTargetsINC;
	
	
	FText TextCurrent = FText::AsNumber(current);
	FText TextTotal = FText::AsNumber(TotalTargets);
	
	T_Encounter->SetText(FText::Format(LOCTEXT( "EncounterStarted","Encounter: {0}/{1}"),TextCurrent, 
		TextTotal ));
	
	 SetVisibility(ESlateVisibility::Visible);
}

void UEncountersWidget::OnEncounterEnded()
{	
	T_Encounter->SetText(FText::FromString("Encounter Completed!"));
	GetWorld()->GetTimerManager().SetTimer(DelayCompleteTimer, this, &UEncountersWidget::DelayComplete,1.0f);
}

void UEncountersWidget::OnTargetCountUpdated(int TargetsINC)
{
	int current = TargetsINC;
	FText TextCurrent = FText::AsNumber(current);
	FText TextTotal = FText::AsNumber(TotalTargets);
	
	T_Encounter->SetText(FText::Format(LOCTEXT( "EncounterStarted","Encounter: {0}/{1}"),TextCurrent, 
		TextTotal ));
	
}

void UEncountersWidget::DelayComplete()
{
	SetVisibility(ESlateVisibility::Collapsed);
}


