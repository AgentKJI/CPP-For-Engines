// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterManager.h"
#include "Blueprint/UserWidget.h"
#include "EncountersWidget.generated.h"


class UTextBlock;

UCLASS()
class BLASTER_API UEncountersWidget : public UUserWidget
{
	GENERATED_BODY()
	
		
	UFUNCTION()
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void OnEncounterStarted(int TargetCountINC); 
	
	UFUNCTION()
	void OnEncounterEnded();
	
	UFUNCTION()
	void OnTargetCountUpdated(int TargetsINC);
	
	UFUNCTION()
	void DelayComplete();
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> T_Encounter;
	
	UPROPERTY()
	int TotalTargets;
	
	UPROPERTY()
	TObjectPtr<AEncounterManager> EncounterManager;
	
	UPROPERTY()
	FTimerHandle DelayCompleteTimer;
};
