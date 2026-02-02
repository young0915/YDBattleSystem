// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/YDEnemy.h"
#include "YDBoss.generated.h"

/**
 * 
 */
UCLASS()
class YD_API AYDBoss : public AYDEnemy
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> BossHealthBarWidgetClass;

protected:
	virtual void BeginPlay() override;
	virtual void OnDeath() override;
	
	virtual void PerformAttack(FGameplayTag& AttackTypeTag, FOnMontageEnded& MontageEndedDelegate) override;
	virtual void Parried() override;
};
