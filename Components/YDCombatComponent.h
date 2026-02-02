// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "Cores/YDDefine.h"
#include "Interfaces/YDCombatInterface.h"
#include "YDCombatComponent.generated.h"

class AYDWeapon;

DECLARE_MULTICAST_DELEGATE_OneParam(FDelegateOnChangeCombat, bool);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class YD_API UYDCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	FDelegateOnChangeCombat OnChangedCombat;

protected:
	UPROPERTY(VisibleAnywhere, Category= "Weapons")
	TArray<AYDWeapon*> WeaponsBases;

	UPROPERTY()
	TObjectPtr<AYDWeapon> MainWeapon;

	UPROPERTY(EditAnywhere, Category= "Weapons")
	bool bCombatEnabled = false;

	UPROPERTY()
	bool bBlockingEnabled = false;

	UPROPERTY(VisibleAnywhere, Category= "Weapons")
	FGameplayTag LastAttackType;

	UPROPERTY(EditAnywhere, Category= "Weapons")
	TMap<ECombatType, TSubclassOf<AYDWeapon>> WeaponMap;

	UPROPERTY(VisibleAnywhere)
	ECombatType CombatType;

	UPROPERTY(VisibleAnywhere)
	ECombatType NextCombatType;


public:
	UYDCombatComponent();

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

public:
	void SetWeapon(AYDWeapon* NewWeapon);
	void SwapWeapon();
	void CelarWeapon();

public:
	FORCEINLINE bool IsCombatEnabled() const { return bCombatEnabled; }

	FORCEINLINE bool IsBlockingEnabled() const {return bBlockingEnabled; }
	FORCEINLINE void SetBlockingEnabled(const bool bEnabled) {bBlockingEnabled = bEnabled; }

	FORCEINLINE ECombatType GetCombatType() const { return CombatType; }
	FORCEINLINE FGameplayTag GEtLastAttackType() const { return LastAttackType; }
	FORCEINLINE void SetLastAttackType(const FGameplayTag& NewAttackTypeTag) { LastAttackType = NewAttackTypeTag; }

	FORCEINLINE TMap<ECombatType, TSubclassOf<AYDWeapon>> GetOwnedWeapons() { return WeaponMap; }
	FORCEINLINE AYDWeapon* GetMainWeapon() const{ return  MainWeapon;}
	
};

