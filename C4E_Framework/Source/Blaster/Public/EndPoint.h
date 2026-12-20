// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactables.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "EndPoint.generated.h"

UCLASS()


class BLASTER_API AEndPoint : public AActor, public IInteractables
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEndReached); 
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEndActivated); 

public:
	// Sets default values for this actor's properties
	AEndPoint();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	bool bAutoActivate  = true;
	FEndActivated EndActivated;
	
	FEndReached EndReached;
	
	
private:
	
	
	UFUNCTION()
	virtual void IInteract_Implementation(APawn* InteractorPawn) override;
	
	UFUNCTION()
	void CollisionOveplapped(UPrimitiveComponent* OverlappedActor, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
		bool bFromSweep, const FHitResult& SweepResult);
	
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> Sphere;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> StaticMesh;
	
	
	
	
	
};
