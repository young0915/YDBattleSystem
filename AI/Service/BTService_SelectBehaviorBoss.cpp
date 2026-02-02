// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Service/BTService_SelectBehaviorBoss.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/YDAttributeComponent.h"
#include "Characters/YDEnemy.h"

void UBTService_SelectBehaviorBoss::UpdateBehavior(UBlackboardComponent* BlackboardComp,
                                                   AYDEnemy* ControlledEnemy) const
{
	
	check(BlackboardComp);
	check(ControlledEnemy);
	
	AActor* TargetActor = Cast<AActor>(BlackboardComp->GetValueAsObject(TargetKey.SelectedKeyName));
	
	if (IsValid(TargetActor))
	{
		if (UYDAttributeComponent* AttributeComponent = ControlledEnemy->GetComponentByClass<UYDAttributeComponent>())
		{
			if (AttributeComponent->GetBaseStamina() <= StaminaCheckValue)
			{
				SetBehaviorKey(BlackboardComp, EAIBehavior::Strafe);
			}
			else
			{
				const float Distance = TargetActor->GetDistanceTo(ControlledEnemy);
	
				if (Distance <= AttackRangeDistance)
				{
					SetBehaviorKey(BlackboardComp, EAIBehavior::MeleeAttack);
				}
				else
				{
					SetBehaviorKey(BlackboardComp, EAIBehavior::Approach);
				}
			}
		}
	}
	else
	{
		SetBehaviorKey(BlackboardComp, EAIBehavior::Idle);
	}
}
