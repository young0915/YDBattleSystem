#include "Components/YDAttributeComponent.h"
#include "YDStateComponent.h"
#include "Cores/YDGameplayTags.h"


UYDAttributeComponent::UYDAttributeComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UYDAttributeComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UYDAttributeComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

bool UYDAttributeComponent::CheckHasEnoughStamina(float StaminaCost) const
{
	return BaseStamina >= StaminaCost;
}

void UYDAttributeComponent::DecreaseStamina(float StaminaCost)
{
	BaseStamina = FMath::Clamp(BaseStamina - StaminaCost, 0, MaxStamina);

	BroadcastAttributeChanged(EAttributeType::Stamina);
}

void UYDAttributeComponent::BroadcastAttributeChanged(EAttributeType InAttributeType) const
{
	if (OnAttributeChanged.IsBound())
	{
		float Ratio = 0.f;
		switch (InAttributeType)
		{
		case EAttributeType::Stamina:
			Ratio =GetStaminaRatio();
			break;
		case EAttributeType::Health:
			Ratio = GetHealthRatio();
			break;
		}
		OnAttributeChanged.Broadcast(InAttributeType, Ratio);
	}
}

void UYDAttributeComponent::ToggleStaminaRegeneration(bool bEnabled, float StartDelay)
{
	if (bEnabled)
	{
		if (GetWorld()->GetTimerManager().IsTimerActive(StaminaRegenTimerHandle) == false)
		{
			GetWorld()->GetTimerManager().SetTimer(StaminaRegenTimerHandle, this,
			                                       &ThisClass::RegenerateStaminaHandler, 0.1f, true, StartDelay);
		}
	}
	else
	{
		GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTimerHandle);
	}
}

void UYDAttributeComponent::TakeDamageAmount(float DamageAmount)
{
	const float MaxDamage = DamageAmount  * (DamageAmount / (DamageAmount + DefenseStat));
	const float TotalDamage = FMath::Clamp(DamageAmount , 0 , MaxDamage);

	//GEngine->AddOnScreenDebugMessage(6, 1.f, FColor::Red, FString::Printf(TEXT("DamageAmount:%f, TotalDamage: %f"), DamageAmount, TotalDamage));

	BaseHealth = FMath::Clamp(BaseHealth - TotalDamage, 0, MaxHealth);
	BroadcastAttributeChanged(EAttributeType::Health);

	if (BaseHealth <= 0)
	{
		if (OnDeath.IsBound())
		{
			OnDeath.Broadcast();
		}

		if (UYDStateComponent* StateComp = GetOwner()->FindComponentByClass<UYDStateComponent>())
		{
			StateComp->SetState(YDGameplayTags::Character_State_Death);
		}
	}
}

void UYDAttributeComponent::HealPlayer(float HealAmount)
{
	BaseHealth  = FMath::Clamp(BaseHealth + HealAmount, 0, MaxHealth);
	BroadcastAttributeChanged(EAttributeType::Health);
}

void UYDAttributeComponent::RegenerateStaminaHandler()
{
	BaseStamina= FMath::Clamp(BaseStamina + StaminaRegenRate, 0.f, MaxStamina);

	BroadcastAttributeChanged(EAttributeType::Stamina);

	if (BaseStamina>= MaxStamina)
	{
		ToggleStaminaRegeneration(false);
	}
}
