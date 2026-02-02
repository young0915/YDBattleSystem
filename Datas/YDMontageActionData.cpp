// Fill out your copyright notice in the Description page of Project Settings.


#include "Datas/YDMontageActionData.h"

UAnimMontage* UYDMontageActionData::GetMontageForTag(const FGameplayTag& GroupTag, const int32 Index) const
{
	if (MontageGroupMap.Contains(GroupTag))
	{
		const FYDMontageGroup& MontageGroup = MontageGroupMap[GroupTag];

		if (MontageGroup.Animations.Num()>0 && MontageGroup.Animations.Num() > Index)
		{
			return MontageGroup.Animations[Index];
		}
	}

	return nullptr;
}

UAnimMontage* UYDMontageActionData::GetRandomAnimMontage(const FGameplayTag& GroupTag) const
{
	if (MontageGroupMap.Contains(GroupTag))
	{
		const FYDMontageGroup& Montage = MontageGroupMap[GroupTag];
		const int32 RandomIndex = FMath::RandRange(0, Montage.Animations.Num() - 1);
		return GetMontageForTag(GroupTag, RandomIndex);
	}
	return nullptr;
}
