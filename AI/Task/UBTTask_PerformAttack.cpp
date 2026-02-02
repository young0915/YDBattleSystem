// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Task/UBTTask_PerformAttack.h"

#include "AIController.h"
#include "Components/YDStateComponent.h"
#include "Interfaces/YDCombatInterface.h"

EBTNodeResult::Type UUBTTask_PerformAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	APawn* ControlledPawn = OwnerComp.GetAIOwner()->GetPawn();
	
	if (!ControlledPawn)
	{
		return EBTNodeResult::Failed;
	}
	
	if (IYDCombatInterface* CombatInterface = Cast<IYDCombatInterface>(ControlledPawn))
	{
		FOnMontageEnded MontageEndedDelegate;
		
		MontageEndedDelegate.BindLambda([this, &OwnerComp, ControlledPawn](UAnimMontage* Montage, bool bInterrupted)
		{
			
			if (::IsValid(&OwnerComp) == false)
			{
				return;
			}
			
			if (UYDStateComponent* StateComponent = ControlledPawn->GetComponentByClass<UYDStateComponent>())
			{
				FGameplayTagContainer CheckTags;
				CheckTags.AddTag(YDGameplayTags::Character_State_Parried);
				CheckTags.AddTag(YDGameplayTags::Character_State_Stunned);
				
				if (StateComponent->IsCurrentStateEqualsToAny(CheckTags) == false)
				{
					StateComponent->ClearState();
				}
			}
			
			FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		});
		
		CombatInterface->PerformAttack(AttackTypeTag, MontageEndedDelegate);
		
		return EBTNodeResult::InProgress;
	}
	
	return EBTNodeResult::Failed;
}
