// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyRocket.h"

#include "Components/ArrowComponent.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
AEnemyRocket::AEnemyRocket()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Rig01 = CreateDefaultSubobject<UStaticMeshComponent>("Rig01");
	Rig01->SetupAttachment(ABaseEnemyTurret::TurretSpin);
	Rig01->SetRelativeLocation(FVector(0.000006f,20.0f,30.0f ));
	Rig01->SetRelativeRotation(FRotator(0.0f,0.0f,179.999619));
	
	TurretPod1 = CreateDefaultSubobject<UStaticMeshComponent>("TurretPod1");
	TurretPod1->SetupAttachment(Rig01);
	TurretPod1->SetRelativeLocation(FVector(0.0f,-2.0f,0.0f));
	TurretPod1->SetRelativeRotation(FRotator(0.0f,0.0f,-179.999634));
	
	Arrow = CreateDefaultSubobject<UArrowComponent>("Arrow");
	Arrow->SetupAttachment(TurretPod1);
	Arrow->SetRelativeLocation(FVector(10.0f,-1.0f,0.0f));
	
	Rig02 = CreateDefaultSubobject<UStaticMeshComponent>("Rig02");
	Rig02->SetupAttachment(ABaseEnemyTurret::TurretSpin);
	Rig02->SetRelativeLocation(FVector(0.000006f,-20.0f,30.0f ));
	
	TurretPod2 = CreateDefaultSubobject<UStaticMeshComponent>("TurretPod2");
	TurretPod2->SetupAttachment(Rig02);
	TurretPod2->SetRelativeLocation(FVector(0.0f,-2.0f,0.0f));

	
	Arrow1 = CreateDefaultSubobject<UArrowComponent>("Arrow1");
	Arrow1->SetupAttachment(TurretPod2);
	Arrow1->SetRelativeLocation(FVector(10.0f,1.0f,0.0f));
	
	GunShake = CreateDefaultSubobject<UTimelineComponent>("GunShakeTimeline");
	RocketShake  = CreateDefaultSubobject<UTimelineComponent>("RocketShakeTimeline");
	RocketShake1 = CreateDefaultSubobject<UTimelineComponent>("RocketShake1Timeline");
	
}

// Called when the game starts or when spawned
void AEnemyRocket::BeginPlay()
{
	Super::BeginPlay();
	GunShakeUpdate.BindDynamic(this, &AEnemyRocket::MachinGunShakeTick);
	GunShake->AddInterpFloat(GunShakeCurve,GunShakeUpdate);
	
	RocketShakeUpdate.BindDynamic(this,&AEnemyRocket::RocketShakeTick);
	RocketShake->AddInterpFloat(RocketShakeCurve,RocketShakeUpdate);
	
	RocketShakeUpdate1.BindDynamic(this,&AEnemyRocket::RocketShakeTick1);
	RocketShake1->AddInterpFloat(RocketShakeCurve,RocketShakeUpdate1);
	
}

// Called every frame
void AEnemyRocket::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemyRocket::TurretFire()
{
	Super::TurretFire();
	
	FVector LookAt = UKismetMathLibrary::MakeVector(TankREF->GetActorLocation().X, 
		TankREF->GetActorLocation().Y, TankREF->GetActorLocation().Z - 20.0f);
	if (Point)
	{
		Point = false; 
		FVector SpawnLocation = Arrow->GetComponentLocation();
		FRotator SpawnRotation = Arrow->GetComponentRotation();
		double PitchTransform = UKismetMathLibrary::FindLookAtRotation(SpawnLocation,LookAt ).Pitch;
		FRotator SpawnNewRotation =FRotator(PitchTransform, SpawnRotation.Yaw, SpawnRotation.Roll);
		
		GetWorld()->SpawnActor(RocketAmmo,&SpawnLocation,&SpawnNewRotation);
	}
	else
	{
		Point = true; 
		FVector SpawnLocation = Arrow1->GetComponentLocation();
		FRotator SpawnRotation = Arrow1->GetComponentRotation();
		double PitchTransform = UKismetMathLibrary::FindLookAtRotation(SpawnLocation,LookAt ).Pitch;
		FRotator SpawnNewRotation =FRotator(PitchTransform, SpawnRotation.Yaw, SpawnRotation.Roll);
		FVector Scale = FVector(1.0f, 1.0f, 1.0f);
		GetWorld()->SpawnActor(RocketAmmo,&SpawnLocation,&SpawnNewRotation);
	}
	MachineGunShake();
	
	
}

void AEnemyRocket::MachineGunShake()
{
	GunShake->PlayFromStart();
	if (Point)
	{
		RocketShake->PlayFromStart();
	}
	else
	{
		RocketShake1->PlayFromStart();
	}
	
}

void AEnemyRocket::MachinGunShakeTick(float TurretMovement)
{
	TurretSpin->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, TurretMovement+7.0f), 
		FRotator(0.0f - TurretMovement, TurretSpin->GetRelativeRotation().Yaw, 0.0f)); 
}

void AEnemyRocket::RocketShakeTick(float TurretMovement)
{
	TurretPod1->SetRelativeLocation(FVector(0.0f, TurretMovement, 0.0f));
}

void AEnemyRocket::RocketShakeTick1(float TurretMovement)
{
	TurretPod2->SetRelativeLocation(FVector(0.0f, TurretMovement, 0.0f));
}



