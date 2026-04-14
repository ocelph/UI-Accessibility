// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"
#include "EnemyTextUI.h"
#include "P6_UserInterfacesGameState.h"
#include "ProjectileActor.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"

// Sets default values
AEnemy::AEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ShootingDelay = 5.0f;
	bCanShoot = true;
	FieldOfView = 45.0f;
	ShootRange = 1000.0f;

	BulletOffset = CreateDefaultSubobject<USceneComponent>("BulletOffset");
	BulletOffset->SetupAttachment(RootComponent);
	
	HealthWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthWidget"));
	HealthWidget->SetupAttachment(RootComponent);
	HealthWidget->SetRelativeLocation(FVector(0, 0, 150));
	
}

// Called when the game starts or when spawned
void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	Target = GetWorld()->GetFirstPlayerController()->GetCharacter();
	
	
	if (HealthWidgetClass)	// Checks that the widget class exists before using it (prevents crashes if it wasn’t assigned in the editor)
	{
		// Assigns which UI to display inside widget component
		HealthWidget->SetWidgetClass(HealthWidgetClass);
		
		// GetUserWidgetObject(...) gets the actual UEnemyTextUI instance
		// Cast<UEnemyTextUI> converts it to your custom C++ type
		UEnemyTextUI* EnemyTextUI = Cast<UEnemyTextUI>(HealthWidget->GetUserWidgetObject());	
		
		EnemyTextUI->CurrentEnemy = this;	// Passes a reference of the current player into the UI, so that the UI can access player data
		EnemyTextUI->UpdateValue();
	}
	
	if (HealthWidget)
	{
		FVector EnemyLoc = GetActorLocation();
		FVector WidgetLoc = HealthWidget->GetComponentLocation();

		UE_LOG(LogTemp, Warning,
			TEXT("Enemy: %s | Widget: %s"),
			*EnemyLoc.ToString(),
			*WidgetLoc.ToString());
	}

}

// Called every frame
void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bCanShoot &&  !bIsRagdolling)
	{
		ReloadTimer += DeltaTime;
		if (ReloadTimer >= ShootingDelay)
		{
			bCanShoot = true;
			ReloadTimer = 0.0f;
		}
	}
	
	if (!Target)
		return;
	if (!ProjectileClass)
		return;
	
	if (bCanShoot && FVector::Distance(GetActorLocation(), Target->GetActorLocation()) <= ShootRange)
	{
		FVector Location = GetActorLocation();
		FVector Direction = Target->GetActorLocation() - Location;
		Direction.Normalize();
		FVector Forward = GetActorForwardVector();
  
		float RotationAngleRad = FMath::Acos(Forward.Dot(Direction));
		float RotationAngleDeg = FMath::RadiansToDegrees(RotationAngleRad);
		
		if (RotationAngleDeg <= FieldOfView)
		{
			FActorSpawnParameters SpawnParam = FActorSpawnParameters();
			SpawnParam.bNoFail = false;
			SpawnParam.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
     
			FVector SpawnLocation = BulletOffset->GetComponentLocation();
			FRotator SpawnRotation = Direction.Rotation();
			AProjectileActor* Projectile = Cast<AProjectileActor>(GetWorld()->SpawnActor(ProjectileClass, &SpawnLocation, &SpawnRotation, SpawnParam));

			if (Projectile)
			{
				Projectile->Parent = this;
				bCanShoot = false;
			}
		}
	}

}

// Called to bind functionality to input
void AEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemy::Ragdoll()
{
	GetMesh()->SetCollisionProfileName("Ragdoll");
	GetMesh()->SetSimulatePhysics(true);
	GetCapsuleComponent()->SetCollisionProfileName("NoCollision");
	GetWorld()->GetTimerManager().SetTimer(RagdollTimerHandle, this, &AEnemy::StopRagdoll, RagdollTime, false);
	bIsRagdolling = true;
	if (HealthWidget)
	{
		HealthWidget->SetVisibility(false);
	}
}

void AEnemy::StopRagdoll()
{
	GetMesh()->SetSimulatePhysics(false);
	GetMesh()->SetCollisionProfileName("CharacterMesh");
	GetCapsuleComponent()->SetWorldLocation(GetMesh()->GetSocketLocation("pelvis"));
	GetMesh()->AttachToComponent(GetCapsuleComponent(), FAttachmentTransformRules::SnapToTargetIncludingScale);
	GetMesh()->SetRelativeLocationAndRotation(FVector(0,0, -90), FRotator(0, -90,0));
	GetCapsuleComponent()->SetCollisionProfileName("Pawn");
	bIsRagdolling = false;
	if (HealthWidget)
	{
		HealthWidget->SetVisibility(true);
	}
}

void AEnemy::DealDamage(float Damage)
{
	CurrentHealth = FMath::Clamp(CurrentHealth - Damage, 0.0f, MaxHealth);

	if (HealthWidget)
	{
		UEnemyTextUI* EnemyTextUI = Cast<UEnemyTextUI>(HealthWidget->GetUserWidgetObject());
		if (EnemyTextUI)
		{
			EnemyTextUI->UpdateValue();
		}
	}
	
	if (CurrentHealth <= 0)
	{
		AP6_UserInterfacesGameState* GameState = Cast<AP6_UserInterfacesGameState>(GetWorld()->GetGameState());
		if (GameState)
		{
			GameState->Score(true);
		}
		
		Destroy();
	}
}



