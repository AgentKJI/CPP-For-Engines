// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyMachineGun.h"

#include "Components/ArrowComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Particles/ParticleSystemComponent.h"


// Sets default values
AEnemyMachineGun::AEnemyMachineGun()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	ArrowComponent = CreateDefaultSubobject<UArrowComponent>("ArrowComponent");	
	ArrowComponent->SetupAttachment(ABaseEnemyTurret::TurretSpin);
	ArrowComponent->SetRelativeLocation(FVector(32.0f, 0.0f, 18.0f));
	//ArrowComponent->ArrowSize(0.2);
	//ArrowComponent->ArrowLength(80.0f);
	//ArrowComponent->ScreenSize(0.0025);
	
	GunShake = CreateDefaultSubobject<UTimelineComponent>("GunShakeTimeline");
	
	
}

// Called when the game starts or when spawned
void AEnemyMachineGun::BeginPlay()
{
	Super::BeginPlay();
	
	GunShakeUpdate.BindDynamic(this, &AEnemyMachineGun::MachinGunShakeTick);
	GunShake->AddInterpFloat(GunShakeCurve,GunShakeUpdate);
	
	
}

// Called every frame
void AEnemyMachineGun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}


void AEnemyMachineGun::MachinGunShakeTick(float TurretMovement)
{
	TurretSpin->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, TurretMovement+7.0f), 
		FRotator(0.0f - TurretMovement, TurretSpin->GetRelativeRotation().Yaw, 0.0f)); 
	
}

void AEnemyMachineGun::TurretFire()
{
	Super::TurretFire();
	FVector CurrentArrowLocation = ArrowComponent->GetComponentLocation();	
	 
	FVector EndTrace = CurrentArrowLocation+ (ArrowComponent->GetForwardVector() * 500.0f);
	bool returnValue = UKismetSystemLibrary::LineTraceSingle(this,CurrentArrowLocation, EndTrace,TraceTypeQuery1,
		false, ABaseEnemyTurret::ActorsToIgnore, EDrawDebugTrace::None,HitResult, true); 
	
	FVector ImpactPoint= HitResult.ImpactPoint; 

	if (returnValue) 
	{  
		UGameplayStatics::ApplyDamage(HitResult.GetActor(), 1.0f, nullptr, 
			nullptr, nullptr);
		
		ParticleObjectRef = UGameplayStatics::SpawnEmitterAtLocation(this,
			LineTraceBeam, CurrentArrowLocation);
		
		ParticleObjectRef->SetBeamTargetPoint(0, ImpactPoint,0);
		UGameplayStatics::SpawnEmitterAtLocation(this, RocketExplosion, ImpactPoint,
			FRotator(0.0f, 0.0f, 0.0f), FVector(0.25f, 0.25f, 0.25f));
	}
	else
	{
		ParticleObjectRef = UGameplayStatics::SpawnEmitterAtLocation(this, LineTraceBeam, CurrentArrowLocation);
		ParticleObjectRef->SetBeamTargetPoint(0, EndTrace,0);
	}
	GunShake->PlayFromStart();
	  
	
	
}




















