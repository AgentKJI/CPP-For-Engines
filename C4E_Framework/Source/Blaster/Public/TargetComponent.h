// Fill out your copyright notice in the Description page of Project Settings.

#pragma once



#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TargetComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTargetDestroyed);

UCLASS(Blueprintable,ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UTargetComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UTargetComponent();
	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void ActivateTarget();
protected:
	// Called when the game starts

	
public:
	// Called every frame
	UPROPERTY()
	FTargetDestroyed OnTargetDestroyed;
	
private:
	UFUNCTION()
	void OnOwnerDestroyed(AActor* DestroyedActor);
	
//fix this

	

	
};
