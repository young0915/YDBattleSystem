
#pragma once

#include "CoreMinimal.h"
#include "Cores/YDDefine.h"
#include "Datas/YDMontageActionData.h"
#include "Equipments/YDEquipment.h"
#include "YDWeapon.generated.h"

class UYDCombatComponent;
class UYDWeaponCollisionComponent;
struct FGameplayTag;

UCLASS()
class YD_API AYDWeapon : public AYDEquipment
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, Category = "Equipment | Socket")
	FName EquipSocketName;

	UPROPERTY(EditAnywhere, Category = "Equipment | Socket")
	FName UnequipSocketName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "Equipment")
	ECombatType CombatType = ECombatType::Sword;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "Equipment | Animation")
	TObjectPtr<UYDMontageActionData> MontageActionData;
	
protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UYDWeaponCollisionComponent> WeaponCollision;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UYDWeaponCollisionComponent> SecondWeaponCollision;

	UPROPERTY()
	TObjectPtr<UYDCombatComponent> CombatComponent;

	// Data Section
protected:
	UPROPERTY(EditAnywhere)
	TMap<FGameplayTag, float> StaminaCostMap;

	UPROPERTY(EditAnywhere)
	float BaseDamage = 15.f;

	UPROPERTY(EditAnywhere)
	TMap<FGameplayTag, float> DamageMultiplierMap;

public:
	AYDWeapon();

public:
	virtual void EquipItem(bool IsLeftWeapon = false) override;
	virtual void UnEquipItem() override;

	UAnimMontage* GetMontageForTag(const FGameplayTag& Tag, const int32 Index =0) const;
	UAnimMontage* GetRandomMontageForTag(const FGameplayTag& Tag) const;

	float GetAttackDamage() const;
	float GetStaminaCost(const FGameplayTag& InTag) const;

	FORCEINLINE FName GetSocketName() const { return EquipSocketName; }
	FORCEINLINE ECombatType GetCombatType() const { return CombatType; }

public:
	virtual void ActivateCollision(EWeaponCollisionType InCollisionType);
	virtual void DeactivateCollision(EWeaponCollisionType InCollisionType);

	
public :
	void OnHitActor(const FHitResult& Hit);
};
