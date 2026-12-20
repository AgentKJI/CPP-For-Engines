// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactables.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "Buttons.generated.h"

UCLASS()
class BLASTER_API AButtons : public AActor, public IInteractables
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AButtons();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	
	
private:

	
	UPROPERTY()
	UStaticMeshComponent* Cylinder;
	
	UPROPERTY()
	USphereComponent* Sphere;
	UFUNCTION()
	void ComponentOverlapHandler( UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	
	UFUNCTION()
	void EndOverlap(UPrimitiveComponent* OverlappedActor, AActor* OtherActor, UPrimitiveComponent* OtherComp,int32 OtherBodyIndex);
	
	
	void ButtonTriggered();
	
	UPROPERTY()
	bool bIsPressed;
	
	UPROPERTY()
	TArray<AActor*> OverlappedActors;
	
	UPROPERTY()
	TArray<AActor*> LinkedActors;
	
	UFUNCTION()
	void ResetButton();
	
	UPROPERTY()
	UMaterialInterface* TriggeredMaterial;
	
	UPROPERTY()
	UMaterialInterface* ResetButtonMaterial;
	
};
