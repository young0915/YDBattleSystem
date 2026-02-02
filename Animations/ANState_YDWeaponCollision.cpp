// Fill out your copyright notice in the Description page of Project Settings.


#include "Animations/ANState_YDWeaponCollision.h"

#include "Interfaces/YDCombatInterface.h"

UANState_YDWeaponCollision::UANState_YDWeaponCollision(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UANState_YDWeaponCollision::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	if (AActor* OwnerActor = MeshComp->GetOwner())
	{
		if (IYDCombatInterface* CombatInterface = Cast<IYDCombatInterface>(OwnerActor))
		{
			CombatInterface->ActivateWeaponCollision(CollisionType);
			UE_LOG(LogTemp, Warning, TEXT("CollisionType: %s"),
	*StaticEnum<EWeaponCollisionType>()->GetNameStringByValue((int64)CollisionType));
		}
	}
}

void UANState_YDWeaponCollision::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (AActor* OwnerActor = MeshComp->GetOwner())
	{
		if (IYDCombatInterface* CombatInterface = Cast<IYDCombatInterface>(OwnerActor))
		{
			CombatInterface->DeactivateWeaponCollision(CollisionType);
		}
	}
}
