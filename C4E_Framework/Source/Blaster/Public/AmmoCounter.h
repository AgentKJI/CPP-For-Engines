// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/HorizontalBox.h"
#include "AmmoCounter.generated.h"

class UTextBlock;
class ATank;

UCLASS(Abstract)
class BLASTER_API UAmmoCounter : public UUserWidget
{
	GENERATED_BODY()
	
	
public: 
	UFUNCTION()
	void SetTank(ATank* tank);
protected:
	
	

	
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TextBlock_44; 
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TextBlock; 
	
	void NativeConstruct() override;
	
	UFUNCTION()
	void Init();
	
	UFUNCTION()
	void UpdateAmmoCounter(int CurrentAmmo);	
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<ATank> TankREF;

	
	
};
