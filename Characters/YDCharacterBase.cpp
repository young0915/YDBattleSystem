// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/YDCharacterBase.h"
#include "Animations/YDAnimInstance.h"
#include "Components/CapsuleComponent.h"
#include "Components/YDCombatComponent.h"
#include "Components/YDStateComponent.h"
#include "Cores/YDGameplayTags.h"
#include "Equipments/YDWeapon.h"
#include "GameFramework/CharacterMovementComponent.h"


AYDCharacterBase::AYDCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	bUseControllerRotationPitch = false;

	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	GetCharacterMovement()->JumpZVelocity = 700.0f;
	GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.0f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	
	StateComponent = CreateDefaultSubobject<UYDStateComponent>(TEXT("State"));
	CombatComponent = CreateDefaultSubobject<UYDCombatComponent>(TEXT("Combat"));
}

void AYDCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	EquipWeapon();

}


void AYDCharacterBase::Attack()
{
	const FGameplayTag AttackTypeTag = GetAttackPerform();
	if (CanPerformAttack(AttackTypeTag))
	{
		ExecuteComboAttack(AttackTypeTag);
	}
}

void AYDCharacterBase::HeavyAttack()
{
	if (CombatComponent->GetCombatType() == ECombatType::Bow)
		return;
	
	const FGameplayTag AttackTypeTag = YDGameplayTags::Character_Attack_Heavy;

	if (CanPerformAttack(AttackTypeTag))
	{
		ExecuteComboAttack(AttackTypeTag);
	}
}

void AYDCharacterBase::ResetCombo()
{
	bComboSequenceRunning = false;
	bCanComboInput = false;
	bSavedComboInput = false;
	ComboCount = 0;
}

void AYDCharacterBase::EquipWeapon()
{
	check(CombatComponent);

	if (CombatComponent->GetOwnedWeapons().Num() > 0)
	{
		FActorSpawnParameters Params;
		Params.Owner = this;

		for (auto& item : CombatComponent->GetOwnedWeapons())
		{
			AYDWeapon* Weapon = GetWorld()->SpawnActor<AYDWeapon>(item.Value, GetActorTransform(), Params);
			Weapon->EquipItem();

			// Default weapons are attached to hand_r,
			// but weapons such as TwinSword also require a left-hand instance.
			if (Weapon->GetCombatType() == ECombatType::TwinSword)
			{
				AYDWeapon* LeftWeapon = GetWorld()->SpawnActor<AYDWeapon>(item.Value, GetActorTransform(), Params);
				LeftWeapon->EquipItem(true);
			}
		}

		if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
		{
			if (UYDAnimInstance* Anim = Cast<UYDAnimInstance>(OwnerCharacter->GetMesh()->GetAnimInstance()))
			{
				Anim->UpdateCombatMode(CombatComponent->GetCombatType());
			}
		}
	}
}

void AYDCharacterBase::SwapWeapon()
{
	check(CombatComponent)
	CombatComponent->SwapWeapon();

	if (UYDAnimInstance* AnimInst = Cast<UYDAnimInstance>(GetMesh()->GetAnimInstance()))
	{
		AnimInst->UpdateCombatMode(CombatComponent->GetMainWeapon()->GetCombatType());
	}
}

void AYDCharacterBase::Parried()
{
}


void AYDCharacterBase::OnDeath()
{
	
}

bool AYDCharacterBase::IsMoving()
{
	if (UCharacterMovementComponent* MovementComp = GetCharacterMovement())
	{
		return MovementComp->Velocity.Size2D() > 3.0f && MovementComp->GetCurrentAcceleration() != FVector::Zero();
	}
	return false;
}

FGameplayTag AYDCharacterBase::GetAttackPerform() const
{
	return YDGameplayTags::Character_Attack_Light;
}

bool AYDCharacterBase::CanPerformAttack(const FGameplayTag& AttackTypeTag) const
{
	if (CombatComponent->GetOwnedWeapons().Num() <=0)
		return false;
	
	check(AttributeComponent);
	check(StateComponent);
	check(CombatComponent);

	FGameplayTagContainer CheckTags;

	const float StaminaCost = CombatComponent->GetMainWeapon()->GetStaminaCost(AttackTypeTag);

	return StateComponent->IsCurrentStateEqualsToAny(CheckTags) == false &&
		AttributeComponent->CheckHasEnoughStamina(StaminaCost);
}

void AYDCharacterBase::ExecuteComboAttack(const FGameplayTag& AttackTypeTag)
{
	if (StateComponent->GetCurrentState() != YDGameplayTags::Character_State_Attacking)
	{
		if (bComboSequenceRunning)
		{
			ComboCount++;
		}
		else
		{
			ResetCombo();
			bComboSequenceRunning = true;
		}

		DoAttack(AttackTypeTag);
		GetWorld()->GetTimerManager().ClearTimer(ComboResetTimerHandle);
	}
	else if (bCanComboInput)
	{
		bSavedComboInput = true;
	}
}

void AYDCharacterBase::DoAttack(const FGameplayTag& AttackTypeTag)
{
	check(StateComponent);
	check(CombatComponent);
	check(AttributeComponent);

	if (const AYDWeapon* Weapon = CombatComponent->GetMainWeapon())
	{
		StateComponent->SetState(YDGameplayTags::Character_State_Attacking);
		StateComponent->ToggleMovementInput(false);
		CombatComponent->SetLastAttackType(AttackTypeTag);

		AttributeComponent->ToggleStaminaRegeneration(false);

		UAnimMontage* Montage = Weapon->GetMontageForTag(AttackTypeTag, ComboCount);
		if (!Montage)
		{
			Montage = Weapon->GetMontageForTag(AttackTypeTag);
		}

		PlayAnimMontage(Montage);

		const float StaminaCost = Weapon->GetStaminaCost(AttackTypeTag);
		AttributeComponent->DecreaseeDefense(StaminaCost);
		AttributeComponent->ToggleStaminaRegeneration(true, 1.5f);
	}
}

void AYDCharacterBase::EnableComboWindow()
{
	bCanComboInput = true;
}

void AYDCharacterBase::DisableComboWindow()
{
	check(CombatComponent);

	bCanComboInput = false;
	if (bSavedComboInput)
	{
		bSavedComboInput = false;
		ComboCount++;
		DoAttack(CombatComponent->GEtLastAttackType());
	}
}

void AYDCharacterBase::ActivateWeaponCollision(EWeaponCollisionType WeaponCollisionType)
{
	if (CombatComponent)
	{
		CombatComponent->GetMainWeapon()->ActivateCollision(WeaponCollisionType);
	}
}

void AYDCharacterBase::DeactivateWeaponCollision(EWeaponCollisionType WeaponCollisionType)
{
	if (CombatComponent)
	{
		CombatComponent->GetMainWeapon()->DeactivateCollision(WeaponCollisionType);
	}
}

void AYDCharacterBase::AttackFinished(const float ComboResetDelay)
{
	if (StateComponent)
	{
		StateComponent->ToggleMovementInput(true);
	}
	GetWorld()->GetTimerManager().SetTimer(ComboResetTimerHandle, this, &ThisClass::ResetCombo,
	                                       ComboResetDelay, false);
}
