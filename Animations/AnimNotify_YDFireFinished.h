// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AnimNotify_YDFireFinished.generated.h"

/**
 * 
 */
UCLASS(meta =(DisplayName="Fire Finished"))
class YD_API UAnimNotify_YDFireFinished : public UAnimNotify
{
	GENERATED_BODY()

public:
	UAnimNotify_YDFireFinished(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};
