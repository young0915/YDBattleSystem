// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/YDCharacterPlayer.h"
#include "EnhancedInputComponent.h"
#include "Blueprint/UserWidget.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Equipments/YDWeapon.h"
#include "Animations/YDAnimInstance.h"
#include "Engine/DamageEvents.h"
#include "Kismet/KismetMathLibrary.h"


AYDCharacterPlayer::AYDCharacterPlayer()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("CameraBoom");
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 300.0f;
	SpringArm->SetRelativeRotation(FRotator(-30.f, 0.f, 0.f));
	SpringArm->bUsePawnControlRotation = true;

	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;

	AttributeComponent = CreateDefaultSubobject<UYDAttributeComponent>("Attribute");
	AttributeComponent->OnDeath.AddUObject(this, &ThisClass::OnDeath);
}

void AYDCharacterPlayer::BeginPlay()
{
	Super::BeginPlay();
	if (AimHUDClass)
	{
		// //	AimHUDClass = creaet
		AimHUD = CreateWidget<UUserWidget>(GetWorld(), AimHUDClass);
		if (AimHUDClass)
		{
			AimHUD->AddToViewport();
			AimHUD->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}

void AYDCharacterPlayer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}


float AYDCharacterPlayer::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
                                     class AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	check(AttributeComponent);
	check(StateComponent);

	bFacingEnemy = UKismetMathLibrary::InRange_FloatFloat(GetDotProductTo(EventInstigator->GetPawn()), -0.1f, 1.0f);

	if (ParriedAttackSucceed())
	{
		if (IYDCombatInterface* CombatInterface = Cast<IYDCombatInterface>(EventInstigator->GetPawn()))
		{
			CombatInterface->Parried();
			return ActualDamage;
		}
	}

	if (CanPerformAttackBlocking())
	{
		AttributeComponent->TakeDamageAmount(0.f);
		AttributeComponent->DecreaseStamina(20.0f);
		StateComponent->SetState(YDGameplayTags::Character_State_Blocking);
	}
	else
	{
		AttributeComponent->TakeDamageAmount(ActualDamage);
		StateComponent->SetState(YDGameplayTags::Character_State_Hit);
	}

	StateComponent->ToggleMovementInput(false);

	if (DamageEvent.IsOfType(FPointDamageEvent::ClassID))
	{
		const FPointDamageEvent* PointDamageEvent = static_cast<const FPointDamageEvent*>(&DamageEvent);

		HitReaction(EventInstigator->GetPawn());
	}


	return ActualDamage;
}


void AYDCharacterPlayer::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem
			= ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AYDCharacterPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AYDCharacterPlayer::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AYDCharacterPlayer::Look);

		EnhancedInputComponent->BindAction(AttackSecondaryAction, ETriggerEvent::Triggered, this,
		                                   &AYDCharacterPlayer::HeavyAttack);
		EnhancedInputComponent->BindAction(AttackSecondaryAction, ETriggerEvent::Completed, this,
		                                   &AYDCharacterPlayer::ResetCombo);

		EnhancedInputComponent->BindAction(RunAction, ETriggerEvent::Triggered, this, &AYDCharacterPlayer::Sprinting);
		EnhancedInputComponent->BindAction(RunAction, ETriggerEvent::Completed, this, &AYDCharacterPlayer::StopSprint);

		EnhancedInputComponent->BindAction(AttackBowAction, ETriggerEvent::Started, this,
		                                   &AYDCharacterPlayer::FireStart);
		EnhancedInputComponent->BindAction(AttackBowAction, ETriggerEvent::Triggered, this,
		                                   &AYDCharacterPlayer::FireArrow);

		EnhancedInputComponent->BindAction(SwapWeaponAction, ETriggerEvent::Started, this,
		                                   &AYDCharacterPlayer::SwapWeapon);
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Canceled, this, &AYDCharacterPlayer::Attack);

		EnhancedInputComponent->BindAction(ParryAction, ETriggerEvent::Started, this, &AYDCharacterPlayer::Parrying);

		EnhancedInputComponent->BindAction(BlockingAction, ETriggerEvent::Started, this, &AYDCharacterPlayer::Blocking);
		EnhancedInputComponent->BindAction(BlockingAction, ETriggerEvent::Completed, this,
		                                   &AYDCharacterPlayer::BlockingEnd);
	}
}


void AYDCharacterPlayer::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwradDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		const FVector RightDirection = FRotationMatrix(Rotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwradDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AYDCharacterPlayer::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	float ControlPitch = 0.f;
	float PitchInput = LookAxisVector.Y;
	if (Controller != nullptr)
	{
		const FRotator ContorlRot = Controller->GetControlRotation();
		ControlPitch = FRotator::NormalizeAxis(ContorlRot.Pitch);
	}

	if (ControlPitch >= 45.0f && ControlPitch <= 90.0f)
	{
		if (PitchInput < 0.0f)
		{
			PitchInput = 0;
		}
	}


	if (Controller != nullptr)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(PitchInput);
	}
}

void AYDCharacterPlayer::SetAimMode(bool AimMode)
{
	if (AimMode)
	{
		bUseControllerRotationYaw = true;
		GetCharacterMovement()->bOrientRotationToMovement = false;
		SpringArm->TargetArmLength = 150.0f;
		FVector NewLocation = Camera->GetRelativeLocation();
		NewLocation.Y = 100.0f;
		Camera->SetRelativeLocation(NewLocation);
		AimHUD->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		bUseControllerRotationYaw = false;
		GetCharacterMovement()->bOrientRotationToMovement = true;
		SpringArm->TargetArmLength = 300.0f;
		Camera->SetRelativeLocation(FVector3d::ZeroVector);
		AimHUD->SetVisibility(ESlateVisibility::Hidden);
	}
}

bool AYDCharacterPlayer::IsDeath() const
{
	check(StateComponent);

	FGameplayTagContainer CheckTags;
	CheckTags.AddTag(YDGameplayTags::Character_State_Death);

	return StateComponent->IsCurrentStateEqualsToAny(CheckTags);
}

void AYDCharacterPlayer::FireStart()
{
	if (CombatComponent->GetCombatType() != ECombatType::Bow)
	{
		return;
	}

	if (AMAttackBowStart)
	{
		if (UYDAnimInstance* AnimInst = Cast<UYDAnimInstance>(GetMesh()->GetAnimInstance()))
		{
			AnimInst->Montage_Play(AMAttackBowStart);
			AnimInst->SetIsCombatEnable(true);
			AnimInst->SetIsBowEnable(true);

			StateComponent->ToggleMovementInput(false);
			SetAimMode();
		}
	}
}

void AYDCharacterPlayer::FireArrow()
{
	SetAimMode();
	const FVector CamStart = Camera->GetComponentLocation();
	const FVector CamEnd = CamStart + Camera->GetForwardVector() * 20000;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.bTraceComplex = true;

	const bool bHit = GetWorld()->LineTraceSingleByChannel(
		Hit, CamStart, CamEnd, ECC_Visibility, Params
	);

	const FVector AimPoint = bHit ? Hit.ImpactPoint : CamEnd;

	const FVector MuzzleLocation = Camera->GetComponentLocation() + Camera->GetForwardVector() * 100.f;

	const FVector Dir = (AimPoint - MuzzleLocation).GetSafeNormal();
	const FRotator SpawnRot = Dir.Rotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = GetInstigator();

	GetWorld()->SpawnActor<AActor>(ProjectileClass, MuzzleLocation, SpawnRot, SpawnParams);

	FireEnd();
}

void AYDCharacterPlayer::FireEnd()
{
	if (AMAttackBowEnd)
	{
		if (UYDAnimInstance* AnimInst = Cast<UYDAnimInstance>(GetMesh()->GetAnimInstance()))
		{
			AnimInst->Montage_Play(AMAttackBowEnd);
			AnimInst->SetIsCombatEnable(false);
			AnimInst->SetIsBowEnable(false);
		}
	}
}


void AYDCharacterPlayer::ResetCombo()
{
	Super::ResetCombo();
}

void AYDCharacterPlayer::Sprinting()
{
	check(AttributeComponent);
	check(StateComponent);

	if (AttributeComponent->CheckHasEnoughStamina(5.f) && IsMoving())
	{
		AttributeComponent->ToggleStaminaRegeneration(false);

		GetCharacterMovement()->MaxWalkSpeed = SprintingSpeed;
		AttributeComponent->DecreaseStamina(0.1f);
		bSprinting = true;
	}
	else
	{
		StopSprint();
	}
}

void AYDCharacterPlayer::StopSprint()
{
	check(AttributeComponent);
	check(StateComponent);

	GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
	AttributeComponent->ToggleStaminaRegeneration(true);
	bSprinting = false;
}

void AYDCharacterPlayer::SwapWeapon()
{
	Super::SwapWeapon();
	
}

void AYDCharacterPlayer::OnDeath()
{
	if (AYDWeapon* MainWeapon = CombatComponent->GetMainWeapon())
	{
		UAnimMontage* Montage = MainWeapon->GetMontageForTag(YDGameplayTags::Character_State_Death);
		PlayAnimMontage(Montage);
	}
	
}

// IsHit -> false(guard) 
void AYDCharacterPlayer::HitReaction(const AActor* Attacker)
{
	check(CombatComponent);
	check(AttributeComponent);
	
	if (AttributeComponent->GetBaseHealth() <=0.0f)
	{
		OnDeath();
		return;
	}

	FGameplayTag ActionTag;
	if (CanPerformAttackBlocking())
	{
		ActionTag = YDGameplayTags::Character_Action_BlockingHit;
	}
	else
	{
		ActionTag = YDGameplayTags::Character_Action_HitReaction;
	}

	if (UAnimMontage* ActionMontage = CombatComponent->GetMainWeapon()->GetMontageForTag(ActionTag))
	{
		PlayAnimMontage(ActionMontage);
	}
}

bool AYDCharacterPlayer::CanPlayerBlockStance() const
{
	check(StateComponent);
	check(CombatComponent);
	check(AttributeComponent);

	AYDWeapon* Weapon = CombatComponent->GetMainWeapon();
	if (!IsValid(Weapon))
	{
		return false;
	}

	FGameplayTagContainer CheckTags;
	CheckTags.AddTag(YDGameplayTags::Character_State_Attacking);
	CheckTags.AddTag(YDGameplayTags::Character_State_Hit);
	CheckTags.AddTag(YDGameplayTags::Character_State_Parrying);

	return StateComponent->IsCurrentStateEqualsToAny(CheckTags) == false &&
		AttributeComponent->CheckHasEnoughStamina(1.f);
}

bool AYDCharacterPlayer::CanPerformAttackBlocking() const
{
	check(CombatComponent);
	check(AttributeComponent);
	return bFacingEnemy && CombatComponent->IsBlockingEnabled() && AttributeComponent->CheckHasEnoughStamina(1.f);
}


bool AYDCharacterPlayer::CanPerformParry() const
{
	check(CombatComponent);
	check(StateComponent);
	check(AttributeComponent);

	AYDWeapon* Weapon = CombatComponent->GetMainWeapon();
	if (!IsValid(Weapon))
	{
		return false;
	}

	FGameplayTagContainer CheckTags;
	CheckTags.AddTag(YDGameplayTags::Character_State_Attacking);
	CheckTags.AddTag(YDGameplayTags::Character_State_Hit);
	CheckTags.AddTag(YDGameplayTags::Character_State_Blocking);
	CheckTags.AddTag(YDGameplayTags::Character_State_Death);
	CheckTags.AddTag(YDGameplayTags::Character_State_Parrying);

	return StateComponent->IsCurrentStateEqualsToAny(CheckTags) == false &&
		AttributeComponent->CheckHasEnoughStamina(1.f);
}

bool AYDCharacterPlayer::ParriedAttackSucceed() const
{
	check(StateComponent);

	FGameplayTagContainer CheckTags;
	CheckTags.AddTag(YDGameplayTags::Character_State_Parrying);
	return StateComponent->IsCurrentStateEqualsToAny(CheckTags) && bFacingEnemy;
}

void AYDCharacterPlayer::Parrying()
{
	check(StateComponent);
	check(CombatComponent);
	check(AttributeComponent);

	if (CanPerformParry())
	{
		if (const AYDWeapon* Weapon = CombatComponent->GetMainWeapon())
		{
			UAnimMontage* ParryingMontage = Weapon->GetMontageForTag(YDGameplayTags::Character_State_Parrying);

			StateComponent->ToggleMovementInput(false);
			AttributeComponent->ToggleStaminaRegeneration(false);
			AttributeComponent->DecreaseStamina(10.0f);

			PlayAnimMontage(ParryingMontage);

			AttributeComponent->ToggleStaminaRegeneration(true, 1.5f);
		}
	}
}

void AYDCharacterPlayer::Blocking()
{
	check(CombatComponent);
	check(StateComponent);

	if (CombatComponent->GetMainWeapon())
	{
		if (CanPlayerBlockStance())
		{
			GetCharacterMovement()->MaxWalkSpeed = BlockingSpeed;
			CombatComponent->SetBlockingEnabled(true);

			if (UYDAnimInstance* AnimInst = Cast<UYDAnimInstance>(GetMesh()->GetAnimInstance()))
			{
				AnimInst->UpdateBlocking(true);
				StateComponent->SetState(YDGameplayTags::Character_State_Blocking);

				if (UAnimMontage* Blocking = CombatComponent->GetMainWeapon()->GetMontageForTag(
					YDGameplayTags::Character_Action_BlockingHit))
				{
					AnimInst->Montage_Play(Blocking);
				}
			}
		}
	}
}

void AYDCharacterPlayer::BlockingEnd()
{
	check(CombatComponent);
	check(StateComponent);

	CombatComponent->SetBlockingEnabled(false);
	if (UYDAnimInstance* AnimInst = Cast<UYDAnimInstance>(GetMesh()->GetAnimInstance()))
	{
		AnimInst->UpdateBlocking(false);
		StateComponent->ClearState();
		
		if (UAnimMontage* Blocking = CombatComponent->GetMainWeapon()->GetMontageForTag(
			YDGameplayTags::Character_Action_BlockingHitEnd))
		{
			AnimInst->Montage_Play(Blocking);
		}
	}
	GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
}

void AYDCharacterPlayer::HeavyAttack()
{
	Super::HeavyAttack();
}

void AYDCharacterPlayer::Attack()
{
	Super::Attack();
}
