#include "Animations/AnimNotify_YDFireFinished.h"
#include "Characters/YDCharacterPlayer.h"


UAnimNotify_YDFireFinished::UAnimNotify_YDFireFinished(const FObjectInitializer& ObjectInitializer) :Super(ObjectInitializer)
{
}

void UAnimNotify_YDFireFinished::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (AYDCharacterPlayer* LocalCharacter = Cast<AYDCharacterPlayer>(MeshComp->GetOwner()))
	{
		LocalCharacter->SetAimMode(false);
	}
}
