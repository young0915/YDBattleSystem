// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "YDProjectile.generated.h"

UCLASS()
class YD_API AYDProjectile : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category ="State")
	float InitSpeed;

	UPROPERTY(EditDefaultsOnly, Category ="State")
	float MaxSpeed;

	UPROPERTY(EditDefaultsOnly, Category ="State")
	FName ProjectileName;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category ="State")
	TObjectPtr<USphereComponent>  CollisionComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category ="State")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;
	
public:	
	AYDProjectile();
public:
	UFUNCTION()
	void OnOverlapBegin(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnHit(AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& HitResult);

public:
	FORCEINLINE class USphereComponent* GetSphereComponent() const { return CollisionComp; } 
	FORCEINLINE class UProjectileMovementComponent* GetProjectileMovement() const { return ProjectileMovement; } 
};
