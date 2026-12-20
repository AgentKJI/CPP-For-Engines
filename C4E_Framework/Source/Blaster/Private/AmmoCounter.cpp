// Fill out your copyright notice in the Description page of Project Settings.


#include "AmmoCounter.h"

#include "Tank.h"
#include "Components/TextBlock.h"
#include "Kismet/KismetTextLibrary.h"


void UAmmoCounter::NativeConstruct()
{
	Super::NativeConstruct();
	Init();
	
}

void UAmmoCounter::Init()
{
	if (TankREF)
	{
		TankREF->OnUpdateAmmoCounter.AddUniqueDynamic(this, &UAmmoCounter::UpdateAmmoCounter);
		
	}
}

void UAmmoCounter::UpdateAmmoCounter(int CurrentAmmo)
{
	TextBlock->SetText(FText(UKismetTextLibrary::Conv_IntToText(CurrentAmmo)));
}

void UAmmoCounter::SetTank(ATank* tank)
{
	TankREF = tank;
}
