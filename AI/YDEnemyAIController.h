// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Characters/YDEnemy.h"
#include "YDEnemyAIController.generated.h"

/**
 * 
 */
UCLASS()
class YD_API AYDEnemyAIController : public AAIController
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere)
	UBehaviorTree* BehaviorTreeAsset;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UAIPerceptionComponent* AIPerceptionComp;

	FTimerHandle TimerHandle;

	UPROPERTY()
	TObjectPtr<AYDEnemy> ControlledEnemy;

public:
	AYDEnemyAIController();

public:
	void StopUpdateTarget();

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

protected:
	void UpdateTarget() const;
	void SetTarget(AActor* NewTarget)const;
};
