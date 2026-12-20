// Fill out your copyright notice in the Description page of Project Settings.


#include "Buttons.h"

#include "Interactables.h"


// Sets default values
AButtons::AButtons()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Cylinder = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cylinder"));
	Cylinder->SetRelativeScale3D(FVector(0.5,0.5,0.5));
	
	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	
	
}

// Called when the game starts or when spawned
void AButtons::BeginPlay()
{
	Super::BeginPlay();
	Sphere->OnComponentBeginOverlap.AddUniqueDynamic(this, &AButtons::ComponentOverlapHandler);
	Sphere->OnComponentEndOverlap.AddDynamic(this,&AButtons::EndOverlap);
}

// Called every frame
void AButtons::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AButtons::ComponentOverlapHandler(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (!Pawn)
	{
		return;
	}
	
	if (!bIsPressed)
	{
		for (int i= 0; i < LinkedActors.Num(); i++)
		{
			IInteractables::Execute_IInteract(LinkedActors[i], Pawn);
		}
		ButtonTriggered();
	}
	
}

void AButtons::EndOverlap(UPrimitiveComponent* OverlappedActor, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	Sphere->GetOverlappingActors(OverlappedActors, APawn::StaticClass());
	if (OverlappedActors.IsEmpty())
	{
		ResetButton();
	}
}


void AButtons::ButtonTriggered()
{
	Cylinder->SetMaterial(0,TriggeredMaterial);
	bIsPressed = true;
}

void AButtons::ResetButton()
{
	Cylinder->SetMaterial(0,ResetButtonMaterial);
	bIsPressed = false;
}

