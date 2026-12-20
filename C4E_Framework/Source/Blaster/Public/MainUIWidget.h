// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Tank.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "MainUIWidget.generated.h"


UCLASS(Abstract)
class BLASTER_API UMainUIWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	 
	virtual void NativeConstruct() override;
	
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> HealthBar;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TSubclassOf<UHealthComponent> HealthComponentClass;
	
public:
	UFUNCTION(BlueprintCallable)
	void UpdateHealthBar(float newHealthRatio);
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<ATank> TankREF;
	
	
private: 
	void InitHealthBar();
	int TotalTargets;
	

	
	
	
	
	
	
		
};
