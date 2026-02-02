#include "Equipments/YDProjectile.h"
#include "Components/SphereComponent.h"
#include"Characters/YDCharacterBase.h"
#include "Engine.h"
#include "GameFramework/ProjectileMovementComponent.h"

AYDProjectile::AYDProjectile()
{
	PrimaryActorTick.bCanEverTick = true;

	CollisionComp = CreateDefaultSubobject<USphereComponent>(FName("SphereComp"));
	CollisionComp->InitSphereRadius(5.f);
	CollisionComp->SetCollisionProfileName("Bot_Projectile");
	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AYDProjectile::OnOverlapBegin);
	RootComponent = CollisionComp;

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovement");
	ProjectileMovement->UpdatedComponent = CollisionComp;
	ProjectileMovement->InitialSpeed = 2000.f;
	ProjectileMovement->MaxSpeed = 2000.f;
	ProjectileMovement->bRotationFollowsVelocity =true;
	ProjectileMovement->bShouldBounce = true;
	InitSpeed =3.0f;
	
}


void AYDProjectile::OnOverlapBegin(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor,
                                   class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                   const FHitResult& SweepResult)
{

	if (OtherActor && (OtherActor != this) && OtherComp)
	{
		if (OtherActor->IsA(AYDCharacterBase::StaticClass()))
		{
			Destroy();
		}
	}
}

void AYDProjectile::OnHit(AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse,
                          const FHitResult& HitResult)
{
}
