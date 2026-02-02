// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Cores/YDDefine.h"
#include "YDCombatInterface.generated.h"

struct FGameplayTag;

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UYDCombatInterface : public UInterface
{
	GENERATED_BODY()
};

class YD_API IYDCombatInterface
{
	GENERATED_BODY()

public:
	virtual void ActivateWeaponCollision(EWeaponCollisionType WeaponCollisionType) = 0;

	virtual void DeactivateWeaponCollision(EWeaponCollisionType WeaponCollisionType) = 0;

	virtual void PerformAttack(FGameplayTag& AttackTypeTag, FOnMontageEnded& MontageEndedDelegate) {}

	virtual void Parried() {}
};
