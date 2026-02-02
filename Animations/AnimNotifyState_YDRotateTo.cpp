// Fill out your copyright notice in the Description page of Project Settings.


#include "Animations/AnimNotifyState_YDRotateTo.h"
#include "Components/YDRotationComponent.h"


void UAnimNotifyState_YDRotateTo::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                              float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	if (UYDRotationComponent* RotationComp = MeshComp->GetOwner()->GetComponentByClass<UYDRotationComponent>())
	{
		RotationComp->ToggleShouldRotate(true);
	}
}

void UAnimNotifyState_YDRotateTo::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                            const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	if (UYDRotationComponent* RotationComp = MeshComp->GetOwner()->GetComponentByClass<UYDRotationComponent>())
	{
		RotationComp->ToggleShouldRotate(false);
	}
}
