// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "Components/ActorComponent.h"
#include "Cores/YDDefine.h"
#include "Components/ActorComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "YDTargetingComponent.generated.h"



UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class YD_API UYDTargetingComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TargetingRadius = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float FaceLockOnRotationSpeed = 20.0f;

	UPROPERTY(EditAnywhere)
	TEnumAsByte<EDrawDebugTrace::Type> DrawDebugType = EDrawDebugTrace::ForDuration;

	UPROPERTY()
	TObjectPtr<ACharacter> OwnerCharacter;

	UPROPERTY()
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY()
	AActor* LockedTargetActor;

	bool bIsLockOn = false;

public:	
	UYDTargetingComponent();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	void ToggleLockOn();

	void SwithingLockedOnActor(ESwitchingDirection InDirection);
	FORCEINLINE bool IsLockOn() { return bIsLockOn; }

protected:
	void FindTargets(OUT TArray<AActor*>& OutTargets) const;

	AActor* FindClosestTarget(TArray<AActor*>& InTargets, ESwitchingDirection InDirection =ESwitchingDirection::None) const;

	void OrientCamera() const;

	void OrientMovement() const;

	void FaceLockOnActor() const;

	void LockOnTarget();

	void StopLockOn();
};
