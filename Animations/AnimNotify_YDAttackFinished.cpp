// Fill out your copyright notice in the Description page of Project Settings.


#include "Animations/AnimNotify_YDAttackFinished.h"

#include "Characters/YDCharacterBase.h"

UAnimNotify_YDAttackFinished::UAnimNotify_YDAttackFinished(const FObjectInitializer& ObjectInitializer)
:Super(ObjectInitializer)
{
}

void UAnimNotify_YDAttackFinished::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	if (AYDCharacterBase* Character = Cast<AYDCharacterBase>(MeshComp->GetOwner()))
	{
		Character->AttackFinished(ComboResetDelay);
	}
}
