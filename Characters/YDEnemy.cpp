// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/YDEnemy.h"

#include "AIController.h"
#include "BrainComponent.h"
#include "AI/YDEnemyAIController.h"
#include "Animations/YDAnimInstance.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/YDRotationComponent.h"
#include "Components/YDAttributeComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/DamageEvents.h"
#include "Equipments/YDWeapon.h"
#include "Perception/AISense_Damage.h"
#include "UI/YDStatBarWidget.h"

AYDEnemy::AYDEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;

	HealthBarWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarWidget"));
	HealthBarWidgetComponent->SetupAttachment(GetRootComponent());
	HealthBarWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
	HealthBarWidgetComponent->SetDrawSize(FVector2D(100.f, 5.f));
	HealthBarWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	HealthBarWidgetComponent->SetVisibility(false);

	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);

	RotationComp = CreateDefaultSubobject<UYDRotationComponent>("RotatingComponent");

	AttributeComponent = CreateDefaultSubobject<UYDAttributeComponent>("Attribute");
	AttributeComponent->OnAttributeChanged.AddUObject(this, &ThisClass::OnAttributeChanged);
	AttributeComponent->OnDeath.AddUObject(this, &ThisClass::OnDeath);
}

void AYDEnemy::OnDeath()
{
	if (AYDWeapon* MainWeapon = CombatComponent->GetMainWeapon())
	{
		UE_LOG(LogTemp, Display, TEXT("AYDEnemy::OnDeath"));
		UAnimMontage* Montage = MainWeapon->GetMontageForTag(YDGameplayTags::Character_State_Death);
		PlayAnimMontage(Montage);
	}

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->GetBrainComponent()->StopLogic(TEXT("Death"));
	}

	if (UCapsuleComponent* CapsuleComp = GetCapsuleComponent())
	{
		CapsuleComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	SetDeathState();
}

void AYDEnemy::SetDeathState()
{
	if (StateComponent)
	{
		StateComponent->SetState(YDGameplayTags::Character_State_Death);
	}

	// Add AI Controller
	if (AYDEnemyAIController* AIController = Cast<AYDEnemyAIController>(GetController()))
	{
		AIController->StopUpdateTarget();
	}

	ToggleHealthBarVisibility(false);
}

void AYDEnemy::BeginPlay()
{
	Super::BeginPlay();
	SetupHealthBar();
}

void AYDEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

float AYDEnemy::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
                           class AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (AttributeComponent)
	{
		AttributeComponent->TakeDamageAmount(ActualDamage);
	}

	if (DamageEvent.IsOfType(FPointDamageEvent::ClassID))
	{
		const FPointDamageEvent& PointDamageEvent = static_cast<const FPointDamageEvent&>(DamageEvent);
	
		FVector HitLocation = PointDamageEvent.HitInfo.Location;
	
		UAISense_Damage::ReportDamageEvent(GetWorld(), this, EventInstigator->GetPawn(), ActualDamage, HitLocation,
		                                   HitLocation);
	
		HitReaction(EventInstigator->GetPawn());
	}

	return ActualDamage;
}

void AYDEnemy::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorld()->GetTimerManager().ClearTimer(ParriedDelayTimerHandle);
	GetWorld()->GetTimerManager().ClearTimer(StunnedDelayTimerHandle);
	Super::EndPlay(EndPlayReason);
}


void AYDEnemy::PerformAttack(FGameplayTag& AttackTypeTag, FOnMontageEnded& MontageEndedDelegate)
{
	check(StateComponent);
	check(AttributeComponent);
	check(CombatComponent);

	FGameplayTagContainer CheckTags;
	CheckTags.AddTag(YDGameplayTags::Character_State_Stunned);
	if (StateComponent->IsCurrentStateEqualsToAny(CheckTags))
	{
		return;
	}

	if (const AYDWeapon* Weapon = CombatComponent->GetMainWeapon())
	{
		StateComponent->SetState(YDGameplayTags::Character_State_Attacking);
		CombatComponent->SetLastAttackType(AttackTypeTag);
		AttributeComponent->ToggleStaminaRegeneration(false);

		if (Weapon->GetCombatType() == ECombatType::Bow)
		{
			if (BowMontage)
			{
				if (UYDAnimInstance* AnimInst = Cast<UYDAnimInstance>(GetMesh()->GetAnimInstance()))
				{
					AnimInst->Montage_Play(BowMontage);
				}
			}
		}
		else
		{
			if (UAnimMontage* Montage = Weapon->GetRandomMontageForTag(AttackTypeTag))
			{
				if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
				{
					AnimInstance->Montage_Play(Montage);
					AnimInstance->Montage_SetEndDelegate(MontageEndedDelegate, Montage);
				}
			}
		}

		const float StaminaCost = Weapon->GetStaminaCost(AttackTypeTag);
		AttributeComponent->DecreaseeDefense(StaminaCost);
		AttributeComponent->ToggleStaminaRegeneration(true, 1.5f);
	}
}

void AYDEnemy::Parried()
{
	check(StateComponent);
	check(CombatComponent);

	StopAnimMontage();
	StateComponent->SetState(YDGameplayTags::Character_State_Stunned);

	const float DelaySeconds = PlayAnimMontage(StunStart) + 4.0f;

	FTimerDelegate TimerDelegate;
	TimerDelegate.BindLambda([this]()
	{
		FGameplayTagContainer CheckTags;
		CheckTags.AddTag(YDGameplayTags::Character_State_Stunned);
		if (StateComponent->IsCurrentStateEqualsToAny(CheckTags))
		{
			StateComponent->ClearState();
			PlayAnimMontage(StunEnd);
		}
	});

	GetWorld()->GetTimerManager().SetTimer(StunnedDelayTimerHandle, TimerDelegate, DelaySeconds, false);
}

void AYDEnemy::FireArrow()
{
	check(CombatComponent);

	if (!CombatComponent->GetMainWeapon() && CombatComponent->GetCombatType() != ECombatType::Bow || !BowMontage)
	{
		return;
	}
	const FVector Start = GetActorLocation() + FVector(0.f, 0.f, 50.f); // 적(본인) 위치 약간 위
	const FVector TargetLoc = TargetAI->GetActorLocation() + FVector(0.f, 0.f, 50.f);

	const FVector ToTargetDir = (TargetLoc - Start).GetSafeNormal();
	const FVector End = Start + ToTargetDir * 20000.f;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.bTraceComplex = true;

	const bool bHit = GetWorld()->LineTraceSingleByChannel(
		Hit, Start, End, ECC_Visibility, Params
	);

	//DrawDebugLine (GetWorld(), Start, End, bHit ? FColor::Red : FColor::Green, false, 2.0f, 0, 2.0f);

	const FVector AimPoint = bHit ? Hit.ImpactPoint : TargetLoc;

	const FVector MuzzleLocation = Start;

	const FVector Dir = (AimPoint - MuzzleLocation).GetSafeNormal();
	const FRotator SpawnRot = Dir.Rotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;

	SpawnParams.Instigator = GetInstigator();

	GetWorld()->SpawnActor<AActor>(ProjectileClass, MuzzleLocation, SpawnRot, SpawnParams);
}

void AYDEnemy::OnAttributeChanged(EAttributeType Attribute, float InValue)
{
	if (Attribute == EAttributeType::Health)
	{
		if (HealthBarWidgetComponent)
		{
			if (const UYDStatBarWidget* StatBar = Cast<UYDStatBarWidget>(HealthBarWidgetComponent->GetWidget()))
			{
				StatBar->SetRatio(InValue);
			}
		}

		if (PhaseRule.Num() > 0 && InValue < 1.0f)
		{
			ECombatType CurrentCombattype = CombatComponent->GetCombatType();
			ECombatType NextCombattype = CombatComponent->GetCombatType();
			for (const TPair<float, ECombatType> KV : PhaseRule)
			{
				if (InValue < KV.Key)
				{
					NextCombattype = KV.Value;
					if (CurrentCombattype != NextCombattype)
					{
						SwapWeapon();
					}
				}
			}
		}
	}
}

void AYDEnemy::SetupHealthBar()
{
	if (HealthBarWidgetComponent)
	{
		if (UYDStatBarWidget* StatBar = Cast<UYDStatBarWidget>(HealthBarWidgetComponent->GetWidget()))
		{
			StatBar->FillColorAndOpacity = FLinearColor::Red;
		}
	}

	if (AttributeComponent)
	{
		AttributeComponent->BroadcastAttributeChanged(EAttributeType::Health);
	}
}

void AYDEnemy::ToggleHealthBarVisibility(bool bVisibility)
{
	if (HealthBarWidgetComponent)
	{
		HealthBarWidgetComponent->SetVisibility(bVisibility);
	}
}

void AYDEnemy::SeesTarget(AActor* InTargetActor)
{
	TargetAI = InTargetActor;
}

void AYDEnemy::HitReaction(const AActor* Attacker)
{
	check(AttributeComponent);
	check(CombatComponent);
	
	if (AttributeComponent->GetBaseHealth() <=0.0f)
	{
		OnDeath();
		return;
	}

	float StunnedDelay = 0.f;
	float DelaySeconds = 0.f;
	bool StunOn = false;

	if (StunnedRate >= FMath::RandRange(1, 100))
	{
		StateComponent->SetState(YDGameplayTags::Character_State_Stunned);
		StunnedDelay = FMath::RandRange(0.5f, 3.f);
		StunOn = true;
	}

	GetWorld()->GetTimerManager().ClearTimer(StunnedDelayTimerHandle);

	if (StunOn)
	{
		DelaySeconds = PlayAnimMontage(StunStart) + 4.0f;
	}
	else
	{
		if (UAnimMontage* HitReactMontage = CombatComponent->GetMainWeapon()->GetMontageForTag(
			YDGameplayTags::Character_Action_HitReaction))
		{
			DelaySeconds = PlayAnimMontage(HitReactMontage) + StunnedDelay;
		}
	}

	FTimerDelegate TimerDelegate;
	TimerDelegate.BindLambda([this, StunOn]()
	{
		FGameplayTagContainer CheckTags;
		CheckTags.AddTag(YDGameplayTags::Character_State_Stunned);
		if (StateComponent->IsCurrentStateEqualsToAny(CheckTags))
		{
			StateComponent->ClearState();
			if (StunOn)
			{
				PlayAnimMontage(StunEnd);
			}
		}
	});

	GetWorld()->GetTimerManager().SetTimer(StunnedDelayTimerHandle, TimerDelegate, DelaySeconds, false);
	
	UE_LOG(LogTemp, Display, TEXT("Attribute Hp : %.2f"), AttributeComponent->GetBaseHealth());
}
