// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "YDMontageActionData.generated.h"

USTRUCT(BlueprintType)
struct FYDMontageGroup
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UAnimMontage*> Animations;
};

UCLASS()
class YD_API UYDMontageActionData : public UPrimaryDataAsset
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, DisplayName= "Montage Groups")
	TMap<FGameplayTag, FYDMontageGroup> MontageGroupMap;

	public:
	UAnimMontage* GetMontageForTag(const FGameplayTag& GroupTag, const int32 Index) const;
	UAnimMontage* GetRandomAnimMontage(const FGameplayTag& GroupTag) const;
	
};
