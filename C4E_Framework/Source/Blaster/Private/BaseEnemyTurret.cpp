// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseEnemyTurret.h"

#include "HealthComponent.h"

#include "Components/SphereComponent.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Microsoft/COMPointer.h"


// Sets default values
ABaseEnemyTurret::ABaseEnemyTurret()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	//BoxComponent
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	BoxComponent->SetupAttachment(RootComponent);
	
	//Baseplate
	Baseplate = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Baseplate"));
	Baseplate->SetupAttachment(BoxComponent);
	Baseplate->SetRelativeLocation(FVector(0.0f,0.0f,-30.0));
	
	//TurretSpin
	TurretSpin=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TurretSpin"));
	TurretSpin->SetupAttachment(Baseplate);
	TurretSpin->SetRelativeLocation(FVector(0.0f,0.0f,7.0f));
	//Danger Zone
	DangerZone = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DangerZone"));
	DangerZone -> SetupAttachment(BoxComponent);	
	DangerZone->SetActive(false);
	//Health1
	Health1 = CreateDefaultSubobject<UHealthComponent>(TEXT("Health1"));
	
	//TargetComponent
	Target1 = CreateDefaultSubobject<UTargetComponent>(TEXT("Target1"));
	
	//SphereCollider
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SphereComponent->SetupAttachment(Baseplate);
	SphereComponent->SetSphereRadius(Range);
}

void ABaseEnemyTurret::SpawnChargeUp_Implementation(float FXBuildUp)
{
}

// Called when the game starts or when spawned
void ABaseEnemyTurret::BeginPlay()
{
	Super::BeginPlay();
	Health1->ResetHealth();
	Health1->OnDeath.AddDynamic(this,&ABaseEnemyTurret::TurretDestroyed);
	SphereComponent->OnComponentBeginOverlap.AddDynamic(this,&ABaseEnemyTurret::InRange);
	SphereComponent->OnComponentEndOverlap.AddDynamic(this,&ABaseEnemyTurret::OutOfRange);

	//GetWorld()->GetTimerManager().SetTimer(TimerHandle, this,&ABaseEnemyTurret::onBaseTurretTimerComplete,UKismetMathLibrary::RandomFloatInRange(0.0f, 0.9f));
		
}

// Called every frame
void ABaseEnemyTurret::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (TankREF!=nullptr)
	{
		
		FRotator TurretRotation =  TurretSpin->GetComponentRotation();
		
		FRotator LookAtRot = UKismetMathLibrary::FindLookAtRotation(TurretSpin->GetComponentLocation(),TankREF->GetActorLocation()); 
		
		FRotator interpResult = UKismetMathLibrary::RInterpTo(TurretRotation, LookAtRot, GetWorld()->GetDeltaSeconds(),2.0f);
		float interpZ =interpResult.Yaw;
		TurretSpin->SetWorldRotation(FRotator(0.0f,interpZ,0.0f));

	}
	
}

void ABaseEnemyTurret::TurretDestroyed(AController* inst, AActor* causer)
{
	UGameplayStatics::SpawnEmitterAtLocation(this, EnemyDeath, 
		ABaseEnemyTurret::GetActorLocation(),FRotator(0,0,0),
		FVector(1.0,1.0,1.0), true, 
		EPSCPoolMethod::None, true);
	this->Destroy();
}

void ABaseEnemyTurret::onBaseTurretTimerComplete()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
	GetWorld()->GetTimerManager().SetTimer(ShootingHandle, this,&ABaseEnemyTurret::Fire, FireRate, true );
	
}

void ABaseEnemyTurret::Fire()
{
	/*bool bHit = UKismetSystemLibrary::SphereTraceMulti(this, GetActorLocation(),FVector(GetActorLocation().X, 
		GetActorLocation().Y,GetActorLocation().Z+1.0f), Range, ETraceTypeQuery::TraceTypeQuery3,
		false, ActorsToIgnore,EDrawDebugTrace::None, HitResults,true
		);
	
	if (bHit)
	{
		
	}
	*/
	TurretFire();
}

void ABaseEnemyTurret::InRange(UPrimitiveComponent* OverlappedActor, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->Implements<UInputable>())
	{
		TankREF = OtherActor;
		
		bInRange = true;
		GetWorld()->GetTimerManager().SetTimer(ShootingHandle, this,&ABaseEnemyTurret::Fire, FireRate, true );
		
	}
}

void ABaseEnemyTurret::OutOfRange(UPrimitiveComponent* OverlappedActor, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor->Implements<UInputable>())
	{
		TankREF = nullptr;
		bInRange = false;
		GetWorld()->GetTimerManager().ClearTimer(ShootingHandle);

	}
}


void ABaseEnemyTurret::TurretFire()
{
	
	return;
}

