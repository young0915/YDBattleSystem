// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/YDBoss.h"

void AYDBoss::BeginPlay()
{
	Super::BeginPlay();
}

void AYDBoss::OnDeath()
{
	Super::OnDeath();
}

void AYDBoss::PerformAttack(FGameplayTag& AttackTypeTag, FOnMontageEnded& MontageEndedDelegate)
{
	Super::PerformAttack(AttackTypeTag, MontageEndedDelegate);
}

void AYDBoss::Parried()
{
	Super::Parried();
}
