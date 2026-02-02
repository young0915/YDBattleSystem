// Fill out your copyright notice in the Description page of Project Settings.


#include "Animations/AnimNotify_YDFire.h"

#include "Characters/YDEnemy.h"

UAnimNotify_YDFire::UAnimNotify_YDFire(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void UAnimNotify_YDFire::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	if (AYDEnemy* LocalEnemy = Cast<AYDEnemy>(MeshComp->GetOwner()))
	{
		LocalEnemy->FireArrow();
	}
}
