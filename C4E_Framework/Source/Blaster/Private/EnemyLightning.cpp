// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyLightning.h"


#include "CascadeParticleSystemComponent.h"

#include "Kismet/GameplayStatics.h"


// Sets default values
AEnemyLightning::AEnemyLightning()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Rig02 = CreateDefaultSubobject<UStaticMeshComponent>(FName("Rig02"));
	Rig02->SetupAttachment(ABaseEnemyTurret::TurretSpin);
	Rig02->SetRelativeLocation(FVector(0.0f,-26.0f,28.0f));
	Rig02->SetRelativeScale3D(FVector(1.0f,2.0f,1.0f));
	Rig02->SetRelativeRotation(FRotator(0.0f,0.0f,0.0f));
	
	
	Rig01 = CreateDefaultSubobject<UStaticMeshComponent>(FName("Rig01"));
	Rig01->SetupAttachment(ABaseEnemyTurret::TurretSpin);
	Rig01->SetRelativeLocation(FVector(0.000045, 26.0f, 28.0f));
	Rig01->SetRelativeScale3D(FVector(1.0f,2.0f,1.0f));
	Rig01->SetRelativeRotation(FRotator(0.0f, 179.999619f,0.0f ));

		
	
	GunShake = CreateDefaultSubobject<UTimelineComponent>(FName("GunShake"));
	
	/*
	LightningCharge1 = CreateDefaultSubobject<UCascadeParticleSystemComponent>(FName("LightningCharge1"));
	LightningCharge1->SetupAttachment(Rig02);
	LightningCharge1->SetRelativeLocation(FVector(0.000045f,-2.5f,0.0f));
	LightningCharge1->SetRelativeScale3D(FVector(1.0f,0.5f,1.0f));
	
	
	
	LightningCharge2= CreateDefaultSubobject<UCascadeParticleSystemComponent>(FName("LightningCharge2"));
	LightningCharge2->SetupAttachment(Rig01);
	LightningCharge2->SetRelativeLocation(FVector(0.000064f,-5.0f,0.0f));
	LightningCharge2->SetRelativeScale3D(FVector(1.0f,0.5f,1.0f));
	LightningCharge2->SetRelativeRotation(FRotator(0.0f, -179.999634f,0.0f ));
	*/
	
}

// Called when the game starts or when spawned
void AEnemyLightning::BeginPlay()
{
	
	
	Super::BeginPlay();


	
	MoveGunShakeUpdate.BindDynamic(this,&AEnemyLightning::MoveGunShakeTick);
	FXBuildUpShakeUpdate.BindDynamic(this,&AEnemyLightning::FXBuildUpTick);
	FIREUpdate.BindDynamic(this,&AEnemyLightning::FIRETimeline);
	
	GunShake->AddInterpFloat(TurretMoveGunShake,MoveGunShakeUpdate);
	GunShake->AddInterpFloat(FXBuildUpGunShake,FXBuildUpShakeUpdate);
	
	GunShake->AddEvent(0.8f, FIREUpdate);
}

void AEnemyLightning::TurretFire()
{

	MachineGunShake();
}

void AEnemyLightning::MachineGunShake()
{
	GunShake->PlayFromStart();
}

void AEnemyLightning::MoveGunShakeTick(float value)
{

	TurretMovement = value;
	
	TurretSpin->SetRelativeLocationAndRotation(FVector(0.0,0.0,
		TurretMovement*5.0f+7.0f), FRotator(0-TurretMovement,
			TurretSpin->GetRelativeRotation().Yaw,0 ));
}

void AEnemyLightning::FXBuildUpTick(float value)
{
	/*
	FXBuildUP = value;
	LightningCharge1->SetFloatParameter(FName("LT1"),FXBuildUP*40.0);
	LightningCharge1->SetFloatParameter(FName("LT2"),FXBuildUP*300.0);
	LightningCharge2->SetFloatParameter(FName("LT1"),FXBuildUP*40.0);
	LightningCharge2->SetFloatParameter(FName("LT2"),FXBuildUP*300.0);
	*/
	SpawnChargeUp(value);
}

// Called every frame
void AEnemyLightning::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}



void AEnemyLightning::FIRETimeline()
{
	FVector currentLocation= GetActorLocation();
	
	UGameplayStatics::SpawnEmitterAtLocation(this,LightningBlast,
		currentLocation);
	
	ObjectTypes.Add(EObjectTypeQuery::ObjectTypeQuery3);
	
	
	UKismetSystemLibrary::SphereTraceMultiForObjects(this, currentLocation, 
		FVector(currentLocation.X,currentLocation.Y,currentLocation.Z), Range,ObjectTypes,
		false, ActorsToIgnoreLightning,EDrawDebugTrace::None, HitResults, true);
	
	int sizeOfArray= HitResults.Num();
	
	for (int i = 0; i < sizeOfArray; i++)
	{
		AActor* HitActor= HitResults[i].GetActor();
		
		UGameplayStatics::ApplyDamage(HitActor,5.0f,
			nullptr, nullptr, nullptr);
		
		UGameplayStatics::SpawnEmitterAttached(LightningHit, 
			HitResults[i].GetComponent(), NAME_None,FVector(0, 0,0), FRotator(0,0,0),
			FVector(1, 1,1),EAttachLocation::SnapToTarget, true, EPSCPoolMethod::None, true);
	}
		
	
		
	
}
















