

#pragma once
#include "InputMappingContext.h"
#include "CoreMinimal.h"
#include "AmmoCounter.h"
#include "MainUIWidget.h"
#include "GameFramework/PlayerController.h"
#include "TankController.generated.h"



UCLASS(Abstract)
class BLASTER_API ATankController : public APlayerController
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputMappingContext> MappingContext;
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputAction> ForwardAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputAction> TurnAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputAction>FireAction;
	
	
	
	void OnForward(const FInputActionInstance& Instance);
	void OnTurn(const FInputActionInstance& Instance);
	void OnFire(const FInputActionInstance& Instance);
	
protected:
	
	virtual void OnPossess(APawn* InPawn) override;
	
	virtual void SetupInputComponent() override;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category=UserInterface)
	TSubclassOf<UMainUIWidget> MainUI;
	
	UPROPERTY(VisibleAnywhere,Category=UserInterface)
	TObjectPtr<UMainUIWidget> MainUIRef;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category=UserInterface)
	TSubclassOf<UAmmoCounter> AmmoCounter;
	
	UPROPERTY(VisibleAnywhere,Category=UserInterface)
	TObjectPtr<UAmmoCounter> AmmoCounterRef;
}; 
