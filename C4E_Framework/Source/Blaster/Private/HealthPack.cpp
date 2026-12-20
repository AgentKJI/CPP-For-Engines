// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthPack.h"

#include "HealthComponent.h"
#include "MovieSceneSequenceID.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AHealthPack::AHealthPack()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	RootComponent = SphereComponent;
	
	Base= CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base"));
	Base-> SetupAttachment(SphereComponent);
	Base->SetRelativeScale3D(FVector(0.125f,0.375f, 0.25f));
	
	HandlePost1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HandlePost1"));
	HandlePost1-> SetupAttachment(Base);
	HandlePost1->SetRelativeLocation(FVector(0.0f,26.666667f, 60.0f));
	HandlePost1->SetRelativeScale3D(FVector(0.25f,0.0625f,0.390625f));
	
	HandlePost2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HandlePost2"));
	HandlePost2-> SetupAttachment(Base);
	HandlePost2->SetRelativeLocation(FVector(0.0f,-26.666667f, 60.0f));
	HandlePost2->SetRelativeScale3D(FVector(0.25f,0.0625f,0.390625f));
	
	HandleBar = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HandleBar"));
	HandleBar-> SetupAttachment(Base);
	HandleBar->SetRelativeLocation(FVector(0.0f,0.0f, 80.0f));
	HandleBar->SetRelativeRotation(FRotator(0.0f,0.0f,90.0f));
	HandleBar->SetRelativeScale3D(FVector(0.25f,0.0625f,0.878906f));
	
	
	RedCross1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RedCross1"));
	RedCross1-> SetupAttachment(Base);
	RedCross1->SetRelativeLocation(FVector(40.0f,0.0f, 0.0f));
	RedCross1->SetRelativeScale3D(FVector(0.3125f,0.0625f,0.390625f));
	
	RedCross2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RedCross2"));
	RedCross2-> SetupAttachment(RedCross1);
	RedCross2->SetRelativeRotation(FRotator(0.0f,0.0f,90.0f));
	
	
	RedCross3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RedCross3"));
	RedCross3-> SetupAttachment(Base);
	RedCross3->SetRelativeLocation(FVector(-40.0f,0.0f, 0.0f));
	RedCross3->SetRelativeScale3D(FVector(0.3125f,0.0625f,0.390625f));
	
	RedCross4 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RedCross4"));
	RedCross4-> SetupAttachment(RedCross3);
	RedCross4->SetRelativeRotation(FRotator(0.0f,0.0f,90.0f));
	
	RotatingMovementComponent = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("RotatingMovementComponent"));
	
	
}

// Called when the game starts or when spawned
void AHealthPack::BeginPlay()
{
	Super::BeginPlay();
	SphereComponent->OnComponentBeginOverlap.AddDynamic(this,&AHealthPack::Overlapped);
}



void AHealthPack::Overlapped(UPrimitiveComponent* OverlappedActor, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	if (OtherActor->Implements<UInputable>())
	{
		if (!isDone)
		{
			isDone = true;
			HealthComponent = OtherActor->FindComponentByClass<UHealthComponent>();
			float newHealth = HealthComponent->CurrentHealth+ HealthPackValue;
			if ( newHealth> HealthComponent->MaxHealth)
			{
				HealthComponent->CurrentHealth = HealthComponent->MaxHealth;
			}
			else
			{
				HealthComponent->CurrentHealth = newHealth;
			}
			HealthComponent->OnHealthModified.Broadcast(false, 0.0,0.0, HealthComponent->CurrentHealth/HealthComponent->MaxHealth);
			Destroy();
		}
	}
}

