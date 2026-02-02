#pragma once

#define COLLISION_OBJECT_TARGETING ECC_GameTraceChannel2

UENUM(BlueprintType)
enum class ECombatType :uint8
{
	TwinSword,
	Sword,
	GreatSword,
	Spear,
	Bow,
	Unarmed,
};

UENUM(BlueprintType)
enum class EAttributeType :uint8
{
	Stamina,
	Health,
};

UENUM(BlueprintType)
enum class EWeaponCollisionType : uint8
{
	MainCollision,
	SecondCollision,
};

UENUM(BlueprintType)
enum class ESwitchingDirection : uint8
{
	None,
	Left,
	Right
};

UENUM(BlueprintType)
enum  class EDamageType :uint8
{
	HitBack,
	KnockBack,
};

UENUM(BlueprintType)
enum  class EAIBehavior :uint8
{
	Idle,
	Patrol,
	MeleeAttack,
	Approach,
	Stunned,
	Strafe
};


UENUM(BlueprintType)
enum  class EAIType :uint8
{
	Enemy, 
	Player
};