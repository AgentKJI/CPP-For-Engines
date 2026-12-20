// Fill out your copyright notice in the Description page of Project Settings.


#include "TimerWidget.h"

#include "Evaluation/IMovieSceneEvaluationHook.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetTextLibrary.h"


void UTimerWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	AGameModeBase* GameModeREF =UGameplayStatics::GetGameMode(this);
	TimerGameRule = GameModeREF->GetComponentByClass<UTimerGameRule>();
	 
	if (TimerGameRule)
	{
		TimerGameRule->OnTimerStarted.AddDynamic(this, &UTimerWidget::OnTimerStarted);
		TimerGameRule->OnTimerTicked.AddDynamic(this, &UTimerWidget::OnTimerTicked);
		TimerGameRule->OnTimerCompleted.AddDynamic(this, &UTimerWidget::OnTimerEnded);
		SetVisibility(ESlateVisibility::HitTestInvisible);
		OnTimerStarted();
	}
	else
	{
		RemoveFromParent();
	}
}

void UTimerWidget::OnTimerStarted()
{
	UpdateText(TimerGameRule->TimerLength);
}

void UTimerWidget::OnTimerTicked(float TimeRemaining)
{
	UpdateText(UKismetMathLibrary::Conv_IntToDouble(UKismetMathLibrary::Round(TimeRemaining)));
	
}

void UTimerWidget::OnTimerEnded()
{
	UpdateText(0.0f);
}

void UTimerWidget::UpdateText(float Seconds)
{
	T_Timer->SetText(UKismetTextLibrary::AsTimespan_Timespan(UKismetMathLibrary::FromSeconds(Seconds)));	
}

