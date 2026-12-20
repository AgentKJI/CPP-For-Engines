// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EndPoint.h"
#include "EndReachedRule.h"
#include "Blueprint/UserWidget.h"
#include "EndReachedWidget.generated.h"

class UTextBlock;

UCLASS()
class BLASTER_API UEndReachedWidget : public UUserWidget
{
	GENERATED_BODY()
	
private: 
	
	UFUNCTION()
	void NativeConstruct() override;
	
	UFUNCTION()
	void OnEndActivated(); 
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> T_Escape;
	
	UPROPERTY()
	int TotalTargets;
	
	UPROPERTY()
	TObjectPtr<AEndPoint> EndPoint;
	 
	UPROPERTY()
	TObjectPtr<UEndReachedRule> EndReachedRule;
	
};
