// Fill out your copyright notice in the Description page of Project Settings.


#include "Animations/AnimNotifyState_YDComboWindow.h"

#include "Characters/YDCharacterBase.h"

UAnimNotifyState_YDComboWindow::UAnimNotifyState_YDComboWindow(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
}

void UAnimNotifyState_YDComboWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (AYDCharacterBase* LocalCharacter = Cast<AYDCharacterBase>(MeshComp->GetOwner()))
	{
		LocalCharacter->EnableComboWindow();
	}
}

void UAnimNotifyState_YDComboWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (AYDCharacterBase* LocalCharacter = Cast<AYDCharacterBase>(MeshComp->GetOwner()))
	{
		LocalCharacter->DisableComboWindow();
	}
}
