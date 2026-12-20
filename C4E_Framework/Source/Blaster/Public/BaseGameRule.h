// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ActorComponent.h"
#include "BaseGameRule.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRuleCompleteSignature,int, RuleID, bool, Successful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRuleUpdateSignature);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent),  Blueprintable)
class BLASTER_API UBaseGameRule : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UBaseGameRule();

protected:
	// Called when the game starts
 
public:
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int RuleID;
	
	UPROPERTY(blueprintReadWrite, EditAnywhere)
	bool Completed;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool MajorRule;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TSubclassOf<class UUserWidget> RuleUI;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, BlueprintCallable)
	FRuleCompleteSignature RuleComplete;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FRuleUpdateSignature RuleUpdate;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void InitRule(int ID);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void UpdateRuleConditions();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void CompleteRule();
	
	
	
	
};
