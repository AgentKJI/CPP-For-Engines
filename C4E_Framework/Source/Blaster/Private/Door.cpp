// Fill out your copyright notice in the Description page of Project Settings.


#include "Door.h"

#include "Kismet/KismetMathLibrary.h"


// Sets default values
ADoor::ADoor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Cube = CreateDefaultSubobject<UStaticMeshComponent>("Cube");
	
	T_Door = CreateDefaultSubobject<UTimelineComponent>("T_Door");
	
	
}


// Called when the game starts or when spawned
void ADoor::BeginPlay()
{
	Super::BeginPlay();
	DoorClosed = Cube->GetComponentLocation();
	

	
	T_DoorTimelineUpdate.BindDynamic(this,&ADoor::T_DoorTimelineTick);
	T_Door->AddInterpFloat(T_DoorTimelineCurve, T_DoorTimelineUpdate);
	
	
	/*
	if (encounterID <0)
		return;
	GetWorld()->GetSubsystem<uEncoNterManagerSubytem>()->RegisterEnoCterEndIntteractor(encounterID);
	*/
}

// Called every frame
void ADoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ADoor::T_DoorTimelineTick(float DeltaTime)
{
	UE_LOG(LogTemp, Warning, TEXT("Door tick alpha: %f"), DeltaTime);
	FVector newLocation = UKismetMathLibrary::VLerp(DoorClosed,DoorClosed+DoorOpenedOffset, DeltaTime);
	
	Cube->SetWorldLocation(newLocation);
	
	
}

void ADoor::T_DoorTimelineFinishedCallBack()
{
	bIsOpen= !bIsOpen ; // fix this 
}


void ADoor::IInteract_Implementation(APawn* InteractorPawn)
{
	IInteractables::IInteract_Implementation(InteractorPawn);
	
	if (InteractorPawn != nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Opened Door"));
		
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Door Open"));
		
	}
	if (bIsOpen)
	{
		CloseDoor();
	}
	else
	{
		OpenDoor();
	}
	
}

void ADoor::CloseDoor()
{
	T_Door->Stop();
}

void ADoor::OpenDoor()
{
	UE_LOG(LogTemp, Warning, TEXT("DOOR HAS BEEN OPEN"));
	
	T_Door->Play();
	UE_LOG(LogTemp, Warning, TEXT("OpenDoor: IsPlaying=%d Length=%f Offset=%s"),
		T_Door->IsPlaying(), T_Door->GetTimelineLength(), *DoorOpenedOffset.ToString());
	
}

