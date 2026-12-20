// Fill out your copyright notice in the Description page of Project Settings.


#include "EndPoint.h"

#include "LandscapeRender.h"
#include "Tank.h"


// Sets default values
AEndPoint::AEndPoint()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	Sphere->SetSphereRadius(100.0f);
	
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 5.0f));
	StaticMesh->SetRelativeScale3D(FVector(100,100,10));
	StaticMesh->SetupAttachment(Sphere);
	
}

// Called when the game starts or when spawned
void AEndPoint::BeginPlay()
{
	Super::BeginPlay();
	Sphere->OnComponentBeginOverlap.AddDynamic(this,&AEndPoint::CollisionOveplapped);
	
	StaticMesh->SetVisibility(bAutoActivate);
	if (bAutoActivate)
	{
		Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		EndActivated.Broadcast();
	}
	else
	{
		Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	
	
}

// Called every frame
void AEndPoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEndPoint::IInteract_Implementation(APawn* InteractorPawn)
{
	IInteractables::IInteract_Implementation(InteractorPawn);
	if (!bAutoActivate)
	{
		StaticMesh->SetVisibility(true);
		Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly); 
		EndActivated.Broadcast();
		
	}
}

void AEndPoint::CollisionOveplapped(UPrimitiveComponent* OverlappedActor, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("Overlap detected"));
	if (OtherActor->Implements<UInputable>())
	{
		UE_LOG(LogTemp, Warning, TEXT("DEFINITYOverlap detected"));
		EndReached.Broadcast();
	}
		
}





