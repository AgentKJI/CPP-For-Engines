// Fill out your copyright notice in the Description page of Project Settings.

#include "MainUIWidget.h"

#include "HealthComponent.h"


void UMainUIWidget::NativeConstruct()
{
	Super::NativeConstruct();
	InitHealthBar();
}

void UMainUIWidget::UpdateHealthBar(float newHealthRatio)
{
	if (HealthBar)
	{
		HealthBar->SetPercent(newHealthRatio);
		
	}
}

void UMainUIWidget::InitHealthBar()
{
	if (TankREF)
	{
		if (TankREF->FindComponentByClass<UHealthComponent>())
		{
			TankREF->OnHealthUpdated.AddUniqueDynamic(this, &UMainUIWidget::UpdateHealthBar);
		}
		
	}
}

