// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/YDStatBarWidget.h"

UYDStatBarWidget::UYDStatBarWidget(const FObjectInitializer& ObjectInitializer) :Super(ObjectInitializer)
{
}

void UYDStatBarWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (StatBar)
	{
		StatBar->SetFillColorAndOpacity(FillColorAndOpacity);
	}
}

void UYDStatBarWidget::SetRatio(float Ratio) const
{
	if (StatBar)
	{
		StatBar->SetPercent(Ratio);
	}
}
