// Fill out your copyright notice in the Description page of Project Settings.
#include "Animations/YDAnimInstance.h"
#include "GameFramework/Character.h"
#include "Characters/YDCharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"


UYDAnimInstance::UYDAnimInstance()
{
}

void UYDAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	Character = Cast<ACharacter>(GetOwningActor());

	if (Character)
	{
		MovementComponent = Character->GetCharacterMovement();
	}
}

void UYDAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (Character == nullptr || MovementComponent == nullptr)
	{
		return;
	}

	Velocity = MovementComponent->Velocity;
	GroundSpeed = Velocity.Size2D();
	bShouldMove = GroundSpeed > 3.f && MovementComponent->GetCurrentAcceleration() != FVector::ZeroVector;
	bIsFalling = MovementComponent->IsFalling();

}

void UYDAnimInstance::AnimNotify_ResetMovementInput()
{
	if (const AYDCharacterBase* LocalCharacter = Cast<AYDCharacterBase>(GetOwningActor()))
	{
		LocalCharacter->GetStateComponent()->ToggleMovementInput(true);
	}
}

void UYDAnimInstance::AnimNotify_ResetState()
{
	if (const AYDCharacterBase* LocalCharacter = Cast<AYDCharacterBase>(GetOwningActor()))
	{
		LocalCharacter->GetStateComponent()->ClearState();
	}
}

void UYDAnimInstance::UpdateCombatMode(const ECombatType InCombatType)
{
	CombatType = InCombatType;
}

void UYDAnimInstance::UpdateBlocking(bool InShouldBlocking)
{
	bShouldBlocking = InShouldBlocking;
}
