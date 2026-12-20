// Fill out your copyright notice in the Description page of Project Settings.


#include "TankShot.h"

#include <iostream>
#include <ostream>

#include "Components/SphereComponent.h"
#include "Interfaces/IPluginManager.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
ATankShot::ATankShot()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	SphereCollider = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollider"));
	SphereCollider->SetSphereRadius(5.0f);
	RootComponent = SphereCollider;
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));	
	StaticMesh->SetRelativeScale3D(FVector(5,5,5));
	StaticMesh->SetupAttachment(SphereCollider);
	
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->InitialSpeed = 500.0f;
	ProjectileMovement->MaxSpeed = 500.0f;
	
}

void ATankShot::BeginPlay()
{
	Super::BeginPlay();
	SphereCollider->OnComponentBeginOverlap.AddUniqueDynamic(this, &ATankShot::ComponentOverlapHandler);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle,this ,&ATankShot::KillShot,0.75f,false);
	
	

}

void ATankShot::ComponentOverlapHandler(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	if (!ApplyDamageDone)
	{
		UGameplayStatics::ApplyDamage(OtherActor, 1.0f, nullptr, nullptr,nullptr );
		UGameplayStatics::SpawnEmitterAtLocation(this,Explosion,ATankShot::GetActorLocation(),
			FRotator(0.0f,0.0f,0.0f),FVector(0.5,0.5,0.5),
			true, EPSCPoolMethod::None, true);
		
		ApplyDamageDone = true;
		Destroy();
	}
	
	
}

void ATankShot::KillShot()
{
	UGameplayStatics::SpawnEmitterAtLocation(this, Shot,  ATankShot::GetActorLocation(),ATankShot::GetActorRotation(), 
		FVector(1,1,1), true, EPSCPoolMethod::None, true);		
	Destroy();
}





 