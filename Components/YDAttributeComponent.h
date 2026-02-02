// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Cores/YDDefine.h"
#include "Components/ActorComponent.h"
#include "YDAttributeComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FDelegateOnAttributeChanged, EAttributeType, float);
DECLARE_MULTICAST_DELEGATE(FOnDeath);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class YD_API UYDAttributeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	FDelegateOnAttributeChanged OnAttributeChanged;

	FOnDeath OnDeath;
protected:
	UPROPERTY(EditAnywhere, Category = "Stamina")
	float BaseStamina = 100.0f;

	UPROPERTY(EditAnywhere, Category = "Stamina")
	float MaxStamina = 100.0f;

	UPROPERTY(EditAnywhere, Category = "Stamina")
	float StaminaRegenRate = 0.2f;

	UPROPERTY(EditAnywhere, Category = "Helath")
	float BaseHealth = 100.0f;

	UPROPERTY(EditAnywhere, Category = "Helath")
	float MaxHealth = 100.0f;

	UPROPERTY()
	float DefenseStat =0.f;

	FTimerHandle StaminaRegenTimerHandle;
	
public:	
	UYDAttributeComponent();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	FORCEINLINE float GetBaseStamina() const { return BaseStamina; };
	FORCEINLINE float GetMaxStamina() const { return MaxStamina; };
	FORCEINLINE float GetBaseHealth() const { return BaseHealth; };
	FORCEINLINE float GetMaxHealth() const { return MaxHealth; };

	FORCEINLINE void IncreaseDefense(const float DefenseAmount)
	{
		DefenseStat = DefenseStat + DefenseAmount;
	}

	
	FORCEINLINE void DecreaseeDefense(const float DefenseAmount)
	{
		DefenseStat = DefenseStat - DefenseAmount;
	}

	FORCEINLINE float GetStaminaRatio() const { return BaseStamina / MaxStamina; };
	FORCEINLINE float GetHealthRatio() const { return BaseHealth / MaxHealth; };

	bool CheckHasEnoughStamina(float StaminaCost) const;

	void DecreaseStamina(float StaminaCost);

	void ToggleStaminaRegeneration(bool bEnabled, float StartDelay = 2.f);

	void BroadcastAttributeChanged(EAttributeType InAttributeType) const;
	void TakeDamageAmount(float DamageAmount);

	void HealPlayer(float HealAmount);

private:
	void RegenerateStaminaHandler();
};

 
