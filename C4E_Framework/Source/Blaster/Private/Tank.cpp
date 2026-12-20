 // Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"

#include "CascadeParticleSystemComponent.h"
#include "HealthComponent.h"
#include "K2Node_SpawnActorFromClass.h"
#include "TraceControlMessages.h"
#include "Camera/CameraComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/TimelineComponent.h"
#include "DSP/WaveTableOsc.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
ATank::ATank()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	TraceType = UEngineTypes::ConvertToTraceType(ECollisionChannel::ECC_Visibility);
	
	
	
	//RotTracks
	RotTracks = CreateDefaultSubobject<UArrowComponent>(TEXT("RotTracks"));
	RotTracks->SetupAttachment(RootComponent);
	
	
	//Plane
	Plane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Plane"));
	Plane->SetupAttachment(RotTracks);
	Plane->SetRelativeLocation(FVector(40.0f,0.000038f,0.0));
	Plane->SetRelativeRotation(FRotator(0.0f, 90.000053f, 0.0f));
	Plane->SetRelativeScale3D(FVector(0.25f, 0.25f, 0.25f));
	
	
	//Track 01
	Track01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Track01"));
	Track01->SetupAttachment(RotTracks);
	Track01->SetRelativeLocation(FVector(0.0f, 10.0f, -20.0f));
	
	//Treads
	Treads = CreateDefaultSubobject<UCascadeParticleSystemComponent>(TEXT("Treads"));
	Treads->SetupAttachment(Track01);
	
	//Track 02
	Track02 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Track02"));
	Track02->SetupAttachment(RotTracks);
	Track02->SetRelativeLocation(FVector(0.0f, -10.0f, -20.0f));
	
	//Treads 1
	Treads1 = CreateDefaultSubobject<UCascadeParticleSystemComponent>(TEXT("Treads2"));
	Treads1->SetupAttachment(Track02);
	
	//Spring Arm
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->SetRelativeRotation(FRotator(-70.f, 0.0f, 0.0f));
	SpringArm->TargetArmLength = 500.0f;
	SpringArm->bDoCollisionTest = false;
	SpringArm->bEnableCameraLag = true;
	
	//Camera
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	
	
	//TCore 01
	TCore01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TCore01"));
	TCore01->SetupAttachment(RootComponent);
	TCore01->SetCollisionProfileName(TEXT("Custom"));
	TCore01->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	TCore01->SetCollisionObjectType(ECC_WorldDynamic);

	
	
	//TGun 01
	TGun01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TGun01"));
	TGun01->SetupAttachment(TCore01);
	TGun01-> SetRelativeLocation(FVector(0.0f, 15.0f, 0.0f));
	
	//W1
	W1 = CreateDefaultSubobject<UArrowComponent>(TEXT("W1"));
	W1->SetupAttachment(TGun01);
	W1->SetRelativeLocation(FVector(34.0f, 0.0f, 5.5f));
	W1->ArrowColor = FColor::Yellow;
	W1->ArrowSize= 0.5f;
	
	//W2
	W2 = CreateDefaultSubobject<UArrowComponent>(TEXT("W2"));
	W2->SetupAttachment(TGun01);
	W2->SetRelativeLocation(FVector(34.0f, 0.0f, -5.5f));
	W2->ArrowColor = FColor::Yellow;
	W2->ArrowSize= 0.5f;
	
	//TGun 02
	TGun02 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TGun02"));
	TGun02->SetupAttachment(TCore01);
	TGun02->SetRelativeLocation(FVector(0.0f, -15.0f, 0.0f));
	
	//W3
	W3 = CreateDefaultSubobject<UArrowComponent>(TEXT("W3"));
	W3->SetupAttachment(TGun02);
	W3->SetRelativeLocation(FVector(34.0f, 0.0f, 5.5f));
	W3->ArrowColor = FColor::Yellow;
	W3->ArrowSize= 0.5f;
	
	//W4
	W4 = CreateDefaultSubobject<UArrowComponent>(TEXT("W4"));
	W4->SetupAttachment(TGun02);
	W4->SetRelativeLocation(FVector(34.0f, 0.0f, -5.5f));
	W4->ArrowColor = FColor::Yellow;
	W4->ArrowSize= 0.5f;
	
	//Health Component
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
	
	//Timelines 
	Gun1Recoil=CreateDefaultSubobject<UTimelineComponent>(TEXT("Gun1 Timeline"));
	Gun2Recoil = CreateDefaultSubobject<UTimelineComponent>(TEXT("Gun2 Timeline"));
}

// Called when the game starts or when spawned
void ATank::BeginPlay()
{
	Super::BeginPlay();
	CurrentAmmoCount = MaxAmmoCount;
	if (RecoilCurve)
	{
		OnGun1Update.BindDynamic(this,&ATank::Gun1Tick);
		Gun1Recoil->AddInterpFloat(RecoilCurve,OnGun1Update);
		OnGun2Update.BindDynamic(this,&ATank::Gun2Tick);
		Gun2Recoil->AddInterpFloat(RecoilCurve,OnGun2Update);
 
	}

	this ->SetRespawnPoint();
	HealthComponent->ResetHealth();
	HealthComponent ->OnDeath.AddUniqueDynamic(this, &ATank::TankDestroyed);
	HealthComponent-> OnHealthModified.AddUniqueDynamic(this, &ATank::HealthChangedHandler);
	CreateHUD();
	
	


}

// Called every frame
void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	APlayerController* CurrentPlayerController= GetLocalViewingPlayerController();
	FHitResult HitResult;
	GetLocalViewingPlayerController()->GetHitResultUnderCursorByChannel(TraceType, 
		true, HitResult);
	FVector newVector = FVector(HitResult.Location.X, HitResult.Location.Y,
TCore01->GetComponentLocation().Z);
	FRotator newRotation=UKismetMathLibrary::FindLookAtRotation(TCore01->GetComponentLocation(), newVector);
	TCore01->SetWorldRotation(newRotation);
}

void ATank::IMove_Implementation(float InputValue)
{
	
	FVector worldDirection= InputValue * RotTracks->GetComponentRotation().Vector();
	AddMovementInput(worldDirection, 0.5f);
}

void ATank::ITurn_Implementation(float InputValue)
{

	RotTracks->AddRelativeRotation(FRotator(0.0f, InputValue, 0.0f));

	
}
void ATank::FireAmmoCount()
{
	if (CurrentAmmoCount>0 && CurrentAmmoCount<=MaxAmmoCount)
	{
		CanFire = true;
		CurrentAmmoCount--;
		OnUpdateAmmoCounter.Broadcast(CurrentAmmoCount);
	}
	else if (CurrentAmmoCount<=0)
	{
		CanFire = false;
	}
}

void ATank::IPrimaryAction_Implementation(bool bPressed)
{
	if (bPressed && !HealthComponent->IsDead() && !bHasFired)
	{
		FireAmmoCount();
		if (CanFire)
		{
			switch (CurrentTurret)
			{
			case 0:
				CurrentTurret = 2;
				FireProjectile(W1,true);
				break;
			
			case 1:
				CurrentTurret = 3;
				FireProjectile(W2,true);
			
				break;
			
			case 2:
				CurrentTurret = 1;
				FireProjectile(W3,false);
			
				break;
			
			case 3:
				CurrentTurret = 0;
				FireProjectile(W4,false);
			
				break;

			}
		}
	}
	
}




 void ATank::Gun1Tick(float value)
 {
	TGun01->SetRelativeLocation(FVector(value, 15.0f, 0.0f));
 }

 void ATank::Gun2Tick(float value)
 {
	TGun02->SetRelativeLocation(FVector(value, -15.0f, 0.0f));
	
 }

 void ATank::ResetFire()
 {
	
	GetWorld()->GetTimerManager().ClearTimer(ResetFireDelay);
	bHasFired = false;
 }

 void ATank::HealthChangedHandler(bool bPostitive, float newHealth, float healthData, float healthRatio)
 {
	OnHealthUpdated.Broadcast(healthRatio);
 }

 void ATank::FireProjectile_Implementation(UArrowComponent* FirePoint, bool Gun01)
 {
	
	if (!TankShot)
	{
		return;
	}
	bHasFired = true;
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParameters.Instigator = this; 
	FVector SpawnLocation = FirePoint->GetComponentLocation();
	FRotator SpawnRotation = FirePoint->GetComponentRotation();
	GetWorld()->SpawnActor(TankShot, &SpawnLocation, &SpawnRotation,SpawnParameters);
	

	
	
	
	if (ShotBase)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, ShotBase, 
			SpawnLocation, SpawnRotation,
			FVector(1,1,1), true,EPSCPoolMethod::None,true);
	}
	
	
	if (Gun01)
	{
		Gun1Recoil->PlayFromStart();
	}
	else
	{
		Gun2Recoil->PlayFromStart();
	}
	
	GetWorld()->GetTimerManager().SetTimer(ResetFireDelay, this, &ATank::ResetFire, 0.2f, false);
	
	
 }


void ATank::Respawn_Implementation()
{
	
	SetActorLocation(RestartPoint);
	HealthComponent->ResetHealth();
	GetCharacterMovement()->SetMovementMode(MOVE_Walking, 0);
	RootComponent->SetVisibility(true, true);
	GetWorld()->GetTimerManager().ClearTimer(RespawnTimerHandle);
	
	
}

void ATank::TankDestroyed_Implementation(AController* Inst, AActor* Cause)
{
	if (!RespawnTimerHandle.IsValid())
	{
		GetCharacterMovement()->DisableMovement();
		GetRootComponent()->SetVisibility(false, true);
		UGameplayStatics::SpawnEmitterAtLocation(this ,TankDeath, GetActorLocation(),
			FRotator(0.0f, 0.0f, 0.0f), FVector(1.0f, 1.0f, 1.0f),
			true,EPSCPoolMethod::None,true );
		
		GetWorld()->GetTimerManager().SetTimer(RespawnTimerHandle,this, &ATank::Respawn, RespawnTime, false);
		
		
	}
	
}

void ATank::CreateHUD_Implementation()
{
	
}

void ATank::SetRespawnPoint_Implementation()
{
	RestartPoint = FVector(this->GetActorLocation().X, this->GetActorLocation().Y, this->GetActorLocation().Z+50.0f);

}



