// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactables.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Actor.h"
#include "Door.generated.h"

UCLASS()
class BLASTER_API ADoor : public AActor, public IInteractables
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADoor();
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(EditAnywhere)
	FVector DoorOpenedOffset;
	
private:
	UPROPERTY()
	TObjectPtr<UTimelineComponent> T_Door;
	
	FOnTimelineFloat T_DoorTimelineUpdate;
	
	FOnTimelineEvent T_DoorTimelineFinished;
	
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCurveFloat> T_DoorTimelineCurve;

	UFUNCTION()
	void T_DoorTimelineTick(float DeltaTime);
	
	UFUNCTION()
	void T_DoorTimelineFinishedCallBack();
	
	virtual void IInteract_Implementation(APawn* InteractorPawn) override;
	
	UFUNCTION()
	void CloseDoor();
	
	UFUNCTION()
	void OpenDoor();
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Cube;
	
	
	
	FVector DoorClosed;
	
	bool bIsOpen = false;
};
