// Fill out your copyright notice in the Description page of Project Settings.
#include "Components/YDCombatComponent.h"

#include "Animations/YDAnimInstance.h"
#include "Characters/YDCharacterBase.h"
#include "Equipments/YDWeapon.h"
#include "GameFramework/Character.h"

UYDCombatComponent::UYDCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UYDCombatComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UYDCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                       FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UYDCombatComponent::SetWeapon(AYDWeapon* NewWeapon)
{
	if (const AActor* OwnerActor = GetOwner())
	{
		AYDWeapon* Weapon = GetWorld()->SpawnActorDeferred<AYDWeapon>(
			AYDWeapon::StaticClass(), OwnerActor->GetActorTransform(),
			nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
		Weapon = NewWeapon;
		WeaponsBases.Add(Weapon);
		Weapon->FinishSpawning(OwnerActor->GetActorTransform());

		if (!bCombatEnabled)
		{
			CombatType = Weapon->GetCombatType();
			MainWeapon = Weapon;
			bCombatEnabled = true;
		}

		if (Weapon->GetCombatType() != CombatType)
		{
			Weapon->SetActorHiddenInGame(true);
			Weapon->SetActorEnableCollision(false);
			Weapon->SetActorTickEnabled(false);
			NextCombatType = Weapon->GetCombatType();
		}
	}
}

void UYDCombatComponent::SwapWeapon()
{
	MainWeapon = nullptr;
	for (auto& Weapon : WeaponsBases)
	{
		if (CombatType != Weapon->GetCombatType())
		{
			Weapon->SetActorHiddenInGame(false);
			Weapon->SetActorEnableCollision(true);
			Weapon->SetActorTickEnabled(true);
			MainWeapon = Weapon; 
		}
		else
		{
			Weapon->SetActorHiddenInGame(true);
			Weapon->SetActorEnableCollision(false);
			Weapon->SetActorTickEnabled(false);
		}
	}

	ECombatType SwapCombatType = CombatType;
	CombatType = NextCombatType;
	NextCombatType = SwapCombatType;

	
}

void UYDCombatComponent::CelarWeapon()
{
	if (WeaponsBases.Num() <= 0)
	{
		return;
	}

	for (auto& Weapon : WeaponsBases)
	{
		if (::IsValid(Weapon))
		{
			Weapon->UnEquipItem();
		}
	}

	WeaponsBases.Empty();
}
