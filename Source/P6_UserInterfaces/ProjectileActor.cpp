// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileActor.h"

#include "P6_UserInterfacesCharacter.h"

// Sets default values
AProjectileActor::AProjectileActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>("Projectile Mesh");
	ProjectileMesh->SetupAttachment(RootComponent);

	MovementSpeed = 2500;
	DamageAmount = 25;
	MaxLifetime = 5;
	CurrentLifetime = 0;

}

// Called when the game starts or when spawned
void AProjectileActor::BeginPlay()
{
	Super::BeginPlay();
	
	ProjectileMesh->OnComponentBeginOverlap.AddDynamic(this, &AProjectileActor::OnProjectileHit);
}

// Called every frame
void AProjectileActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CurrentLifetime += DeltaTime;
	if (CurrentLifetime > MaxLifetime)
	{
		Destroy();
	}

	FVector Movement = GetActorForwardVector() * MovementSpeed * DeltaTime;
	FVector NewLocation = GetActorLocation() + Movement;
	SetActorLocation(NewLocation);
}

void AProjectileActor::OnProjectileHit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!Parent)
		return;
	if (Parent == OtherActor)
		return;

	if (AP6_UserInterfacesCharacter* Character = Cast<AP6_UserInterfacesCharacter>(OtherActor))
	{
		Character->DealDamage(DamageAmount);
		Destroy();
	}

}

