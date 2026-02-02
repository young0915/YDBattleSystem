// Fill out your copyright notice in the Description page of Project Settings.


#include "Equipments/YDWeapon.h"

#include "YDCharacter.h"
#include "Characters/YDCharacterBase.h"
#include "Components/YDCombatComponent.h"
#include "Components/YDWeaponCollisionComponent.h"
#include "Kismet/GameplayStatics.h"

AYDWeapon::AYDWeapon()
{
	WeaponCollision = CreateDefaultSubobject<UYDWeaponCollisionComponent>("MainCollision");
	WeaponCollision->OnHitActor.AddUObject(this, &ThisClass::OnHitActor);

	SecondWeaponCollision = CreateDefaultSubobject<UYDWeaponCollisionComponent>("SecondWeaponCollision");
	SecondWeaponCollision->OnHitActor.AddUObject(this, &ThisClass::OnHitActor);

	// To - Do StatminaCostMap.Add
	// To - DO DamageMultiplierMap
}

void AYDWeapon::EquipItem(bool IsLeftWeapon)
{
	Super::EquipItem();

	CombatComponent = GetOwner()->GetComponentByClass<UYDCombatComponent>();
	if (CombatComponent)
	{
		CombatComponent->SetWeapon(this);
		const FName BaseSocket = EquipSocketName;

		const FString SocketStr = BaseSocket.ToString() + (IsLeftWeapon ? TEXT("_l") : TEXT(""));
		const FName FinalSocket(*SocketStr);

		WeaponCollision->SetWeaponMesh(Mesh);
		WeaponCollision->AddIgnoredActor(GetOwner());

		if (AYDCharacterBase* OwnerCharacter = Cast<AYDCharacterBase>(GetOwner()))
		{
			SecondWeaponCollision->SetWeaponMesh(OwnerCharacter->GetMesh());
			SecondWeaponCollision->AddIgnoredActor(GetOwner());
		}

		AttachToOwner(FinalSocket);
	}
}

void AYDWeapon::UnEquipItem()
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetSimulatePhysics(true);

	SetLifeSpan(1.0f);
}

UAnimMontage* AYDWeapon::GetMontageForTag(const FGameplayTag& Tag, const int32 Index) const
{
	return MontageActionData->GetMontageForTag(Tag, Index);
}

UAnimMontage* AYDWeapon::GetRandomMontageForTag(const FGameplayTag& Tag) const
{
	return MontageActionData->GetRandomAnimMontage(Tag);
}

float AYDWeapon::GetAttackDamage() const
{
	if (const AActor* OwnerActor = GetOwner())
	{
		const FGameplayTag LastAttackType = CombatComponent->GEtLastAttackType();
		if (DamageMultiplierMap.Contains(LastAttackType))
		{
			const float Multiplier = DamageMultiplierMap[LastAttackType];
			return BaseDamage * Multiplier;
		}
	}

	return BaseDamage;
}

float AYDWeapon::GetStaminaCost(const FGameplayTag& InTag) const
{
	if (StaminaCostMap.Contains(InTag))
	{
		return StaminaCostMap[InTag];
	}
	return 0.0f;
}

void AYDWeapon::ActivateCollision(EWeaponCollisionType InCollisionType)
{
	switch (InCollisionType)
	{
	case EWeaponCollisionType::MainCollision:
		WeaponCollision->TurnOnCollision();
		break;
	case EWeaponCollisionType::SecondCollision:
		SecondWeaponCollision->TurnOnCollision();
		break;
	}
}

void AYDWeapon::DeactivateCollision(EWeaponCollisionType InCollisionType)
{
	switch (InCollisionType)
	{
	case EWeaponCollisionType::MainCollision:
		WeaponCollision->TurnOffCollision();
		break;
	case EWeaponCollisionType::SecondCollision:
		SecondWeaponCollision->TurnOffCollision();
		break;
	}
}

void AYDWeapon::OnHitActor(const FHitResult& Hit)
{
	AActor* TargetActor = Hit.GetActor();
	
	// 데미지 방향
	FVector DamageDirection = GetOwner()->GetActorForwardVector();

	// 데미지
	float AttackDamage = GetAttackDamage(); 

	UGameplayStatics::ApplyPointDamage(
		TargetActor,
		AttackDamage,
		DamageDirection,
		Hit,
		GetOwner()->GetInstigatorController(),
		this,
		nullptr);
}
