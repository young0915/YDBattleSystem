// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "Components/YDAttributeComponent.h"
#include "GameFramework/Character.h"
#include "Components/YDStateComponent.h"
#include "Components/YDCombatComponent.h"
#include "Equipments/YDProjectile.h"
#include "Interfaces/YDCombatInterface.h"
#include "YDCharacterBase.generated.h"


class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

UCLASS()
class YD_API AYDCharacterBase : public ACharacter, public IYDCombatInterface
{
	GENERATED_BODY()


	// Component
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UYDCombatComponent> CombatComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UYDStateComponent> StateComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UYDAttributeComponent> AttributeComponent;

protected:
	bool bComboSequenceRunning = false;

	bool bCanComboInput = false;

	int32 ComboCount = 0;

	bool bSavedComboInput = false;

	FTimerHandle ComboResetTimerHandle;

protected:
	UPROPERTY(EditAnywhere, Category="Movement Speed")
	float SprintingSpeed = 750.0f;

	UPROPERTY(EditAnywhere, Category="Movement Speed")
	float NormalSpeed = 550.0f;

	UPROPERTY(VisibleAnywhere, Category = "Movement Speed")
	bool bSprinting = false;

	UPROPERTY(EditAnywhere, Category = "Movement Speed")
	float BlockingSpeed = 250.f;

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Projectile")
	FName ProjectileName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Projectile")
	TSubclassOf<AYDProjectile> ProjectileClass;

public:
	AYDCharacterBase();

protected:
	virtual void BeginPlay() override;

public :
	FORCEINLINE class UYDStateComponent* GetStateComponent() const { return StateComponent; }

protected:
	virtual void Attack();
	virtual void HeavyAttack();
	virtual void ResetCombo();

	void EquipWeapon();
	virtual void SwapWeapon();
	void Parried();

protected:
	virtual void OnDeath();
	bool IsMoving();

	// Attack Section
protected:
	FGameplayTag GetAttackPerform() const;

	bool CanPerformAttack(const FGameplayTag& AttackTypeTag) const;
	void ExecuteComboAttack(const FGameplayTag& AttackTypeTag);
	void DoAttack(const FGameplayTag& AttackTypeTag);

public:
	void AttackFinished(const float ComboResetDelay);
	void EnableComboWindow();
	void DisableComboWindow();

public:
	virtual void ActivateWeaponCollision(EWeaponCollisionType WeaponCollisionType) override;
	virtual void DeactivateWeaponCollision(EWeaponCollisionType WeaponCollisionType) override;
	
	
};

