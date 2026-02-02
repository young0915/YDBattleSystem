// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/YDEnemyAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Characters/YDCharacterPlayer.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AIPerceptionComponent.h"

AYDEnemyAIController::AYDEnemyAIController()
{
	AIPerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>("AIPerception");
}

void AYDEnemyAIController::StopUpdateTarget()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
	SetTarget(nullptr);
}

void AYDEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	ControlledEnemy = Cast<AYDEnemy>(InPawn);

	RunBehaviorTree(BehaviorTreeAsset);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &ThisClass::UpdateTarget, 0.1f, true);
}

void AYDEnemyAIController::OnUnPossess()
{
	ControlledEnemy = nullptr;
	StopUpdateTarget();
	Super::OnUnPossess();
}

void AYDEnemyAIController::UpdateTarget() const
{
	TArray<AActor*> OutActors;
	AIPerceptionComp->GetKnownPerceivedActors(nullptr, OutActors);

	AYDCharacterPlayer* TargetCharacter = Cast<AYDCharacterPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));

	if (OutActors.Contains(TargetCharacter))
	{
		if (!TargetCharacter->IsDeath())
		{
			SetTarget(TargetCharacter);
			ControlledEnemy->ToggleHealthBarVisibility(true);
			ControlledEnemy->SeesTarget(TargetCharacter);
		}
		else
		{
			SetTarget(nullptr);
			ControlledEnemy->ToggleHealthBarVisibility(false);
		}
	}
	else
	{
		SetTarget(nullptr);
		ControlledEnemy->ToggleHealthBarVisibility(false);
	}
}

void AYDEnemyAIController::SetTarget(AActor* NewTarget) const
{
	if (IsValid(Blackboard))
	{
		Blackboard->SetValueAsObject("Target", NewTarget);
	}

	if (IsValid(ControlledEnemy))
	{
		if (UYDRotationComponent* RotationComp = ControlledEnemy->GetComponentByClass<UYDRotationComponent>())
		{
			RotationComp->SetTargetActor(NewTarget);
		}
	}

}
