// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/YDCharacterBase.h"
#include "Components/YDRotationComponent.h"
#include "Engine/TargetPoint.h"
#include "Components/WidgetComponent.h"
#include "YDEnemy.generated.h"


UCLASS()
class YD_API AYDEnemy : public AYDCharacterBase
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UYDRotationComponent> RotationComp;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UWidgetComponent> HealthBarWidgetComponent;

protected:
	UPROPERTY(EditAnywhere, Category= "AI | Patrol")
	TArray<ATargetPoint*> PatrolPath;

	UPROPERTY(VisibleAnywhere, Category= "AI | Patrol")
	int32 PatrolIndex = 0;
		
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI | Phase")
	TMap<float, ECombatType> PhaseRule;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI | Phase")
	TArray<float> Phase;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "Animation")
	TObjectPtr<UAnimMontage> BowMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "Animation")
	TObjectPtr<UAnimMontage> StunStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "Animation")
	TObjectPtr<UAnimMontage> StunEnd;
	
	// Player
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<AActor> TargetAI;

protected:
	FTimerHandle ParriedDelayTimerHandle;
	FTimerHandle StunnedDelayTimerHandle;

	UPROPERTY(EditAnywhere)
	int StunnedRate = 0;

public:
	AYDEnemy();

	virtual void OnDeath() override;
	void SetDeathState();

public:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	                         class AController* EventInstigator, AActor* DamageCauser) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void PerformAttack(FGameplayTag& AttackTypeTag, FOnMontageEnded& MontageEndedDelegate) override;
	virtual void Parried() override;
public:
	void FireArrow();

protected:
	void OnAttributeChanged(EAttributeType Attribute, float InValue);
	void SetupHealthBar();

public:
	void ToggleHealthBarVisibility(bool bVisibility);
	virtual void SeesTarget(AActor* InTargetActor);
	void HitReaction(const AActor* Attacker);
public:
	FORCEINLINE ATargetPoint* GetPatrolPath()
	{
		return PatrolPath.Num() >= (PatrolIndex + 1) ? PatrolPath[PatrolIndex] : nullptr;
	}

	FORCEINLINE void IncrementPatrolIndex()
	{
		PatrolIndex = (PatrolIndex + 1) % PatrolPath.Num();
	}
};
