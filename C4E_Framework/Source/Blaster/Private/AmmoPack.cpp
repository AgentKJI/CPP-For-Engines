// Fill out your copyright notice in the Description page of Project Settings.


#include "AmmoPack.h"


#include "Inputable.h"
#include "Tank.h"
#include "Components/SphereComponent.h"
#include "GameFramework/RotatingMovementComponent.h"


// Sets default values
AAmmoPack::AAmmoPack()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
		SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	RootComponent = SphereComponent;
	
	Base= CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base"));
	Base-> SetupAttachment(SphereComponent);
	Base->SetRelativeScale3D(FVector(0.21875f,0.375f, 0.25f));
	
	Ammo1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ammo1"));
	Ammo1->SetupAttachment(Base);
	Ammo1->SetRelativeLocation(FVector(22.857143f,26.666667f, 40.0f));
	Ammo1->SetRelativeScale3D(FVector(0.25,0.166667,0.5f));
	
	Ammo2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ammo2"));
	Ammo2->SetupAttachment(Base);
	Ammo2->SetRelativeLocation(FVector(-22.857143f,26.666667f, 40.0f));
	Ammo2->SetRelativeScale3D(FVector(0.25,0.166667,0.5f));
	
	Ammo3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ammo3"));
	Ammo3->SetupAttachment(Base);
	Ammo3->SetRelativeLocation(FVector(-22.857143f,0.0f, 40.0f));
	Ammo3->SetRelativeScale3D(FVector(0.25,0.166667,0.5f));
	
	
	Ammo4 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ammo4"));
	Ammo4->SetupAttachment(Base);
	Ammo4->SetRelativeLocation(FVector( 22.857143f,0.0f,40.0f ));

	Ammo4->SetRelativeScale3D(FVector(0.25,0.166667,0.5f));
	
	
	
	Ammo5 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ammo5"));
	Ammo5->SetupAttachment(Base);
	Ammo5->SetRelativeLocation(FVector(22.857143f,-26.666667f, 40.0f));
	Ammo5->SetRelativeScale3D(FVector(0.25,0.166667,0.5f));
	
	Ammo6 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ammo6"));
	Ammo6->SetRelativeLocation(FVector(-22.857143f,-26.666667f, 40.0f));
	Ammo6->SetupAttachment(Base);
	Ammo6->SetRelativeScale3D(FVector(0.25,0.166667,0.5f));
	
	RotatingMovementComponent = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("RotatingMovementComponent"));

	
	
}

// Called when the game starts or when spawned
void AAmmoPack::BeginPlay()
{
	Super::BeginPlay();
	SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &AAmmoPack::Overlapped);
}



void AAmmoPack::Overlapped(UPrimitiveComponent* OverlappedActor, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	if (OtherActor->Implements<UInputable>())
	{
		ATank* tank = Cast<ATank>(OtherActor);
		UE_LOG(LogTemp, Warning, TEXT("Overlap detected"));
		if (!isDone)
		{
		UE_LOG(LogTemp, Warning, TEXT("Overlap detected further"));
			
			isDone = true;
			
			float currentAmmo = tank->CurrentAmmoCount+ AmmoValue;
			float maxAmmo = tank->MaxAmmoCount;
			if ( currentAmmo> maxAmmo )
			{
				currentAmmo = maxAmmo;
			}
			tank->CurrentAmmoCount = currentAmmo;
			tank->OnUpdateAmmoCounter.Broadcast(currentAmmo);
			Destroy();
		}
	}
}

