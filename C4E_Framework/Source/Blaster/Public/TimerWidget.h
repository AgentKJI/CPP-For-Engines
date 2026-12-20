// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TimerGameRule.h"
#include "Blueprint/UserWidget.h"
#include "Components/ScaleBox.h"
#include "Components/TextBlock.h"
#include "TimerWidget.generated.h"


UCLASS(Abstract)
class BLASTER_API UTimerWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
		 
	virtual void NativeConstruct() override;
	
private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> T_Timer;
	
	UPROPERTY(EditAnywhere)
	UTimerGameRule* TimerGameRule;
	
	UPROPERTY()
	int TotalTargets; 
	
	UFUNCTION()
	void OnTimerStarted();
	
	UFUNCTION()
	void OnTimerTicked(float TimeRemaining);
	
	UFUNCTION()
	void OnTimerEnded();
	
	UFUNCTION()
	void UpdateText(float Seconds);
	
};
