// Fill out your copyright notice in the Description page of Project Settings.


#include "EndReachedWidget.h"

#include "Components/TextBlock.h"
#include "GameFramework/GameModeBase.h" 
#include "Kismet/GameplayStatics.h"


void UEndReachedWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	AActor* EndpointREF = UGameplayStatics::GetActorOfClass(this, AEndPoint::StaticClass());
	
	if (EndpointREF)
	{
		EndPoint = Cast<AEndPoint>(EndpointREF);
		 
		if (AGameModeBase* GameModeREF = UGameplayStatics::GetGameMode(this))
		{
			EndReachedRule = GameModeREF->GetComponentByClass<UEndReachedRule>();
			if (EndReachedRule)
			{
				T_Escape->SetText(FText::FromString("Find the Exit!"));
				if (EndPoint->bAutoActivate == true)
				{
					SetVisibility(ESlateVisibility::HitTestInvisible);
				}
				else
				{
					SetVisibility(ESlateVisibility::Collapsed);
					EndPoint->EndActivated.AddDynamic(this, &UEndReachedWidget::OnEndActivated);
				}
			}
			//RemoveFromParent();

		}
		
	}
	RemoveFromParent();
	
	
	
}

void UEndReachedWidget::OnEndActivated()
{
	SetVisibility(ESlateVisibility::HitTestInvisible);
}
