#include "YDGameplayTags.h"

namespace YDGameplayTags
{
	UE_DEFINE_GAMEPLAY_TAG(Character_State_Attacking, "Character.State.Attacking");
	UE_DEFINE_GAMEPLAY_TAG(Character_State_Parrying, "Character.State.Parrying");
	UE_DEFINE_GAMEPLAY_TAG(Character_State_Hit, "Character.State.Hit");
	UE_DEFINE_GAMEPLAY_TAG(Character_State_Blocking, "Character.State.Blocking");
	UE_DEFINE_GAMEPLAY_TAG(Character_State_Stunned, "Character.State.Stunned");
	UE_DEFINE_GAMEPLAY_TAG(Character_State_Parried, "Character.State.Parried");
	UE_DEFINE_GAMEPLAY_TAG(Character_State_Death, "Character.State.Death");
	
	UE_DEFINE_GAMEPLAY_TAG(Character_Action_BlockingHit, "Character.Action.BlockingHit");
	UE_DEFINE_GAMEPLAY_TAG(Character_Action_BlockingHitEnd, "Character.Action.BlockingHitEnd");
	
	UE_DEFINE_GAMEPLAY_TAG(Character_Action_HitReaction, "Character.Action.HitReaction");
	UE_DEFINE_GAMEPLAY_TAG(Character_Action_StunReaction, "Character.Action.StunReaction");
	
	
	UE_DEFINE_GAMEPLAY_TAG(Character_Attack_Light, "Character.Attack.Light");
	UE_DEFINE_GAMEPLAY_TAG(Character_Attack_Running, "Character.Attack.Running");
	UE_DEFINE_GAMEPLAY_TAG(Character_Attack_Special, "Character.Attack.Special");
	UE_DEFINE_GAMEPLAY_TAG(Character_Attack_Heavy, "Character.Attack.Heavy");
	UE_DEFINE_GAMEPLAY_TAG(Character_Attack_Air, "Character.Attack.Air");
}
