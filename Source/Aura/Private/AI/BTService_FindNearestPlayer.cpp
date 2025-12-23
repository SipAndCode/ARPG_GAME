// SipAndCode


#include "AI/BTService_FindNearestPlayer.h"
#include "AIController.h"
#include "BehaviorTree/BTFunctionLibrary.h"
#include "Interaction/CombatInterface.h"
#include "Kismet/GameplayStatics.h"

void UBTService_FindNearestPlayer::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	APawn* OwningPawn = AIOwner->GetPawn();

	/*If owning pawn is the player, target tag it's looking for is enemy*/
	const FName TargetName = OwningPawn->ActorHasTag(FName("Player")) ? FName("Enemy") : FName("Player");

	TArray<AActor*> ActorsWithTag;
	UGameplayStatics::GetAllActorsWithTag(OwningPawn, TargetName, ActorsWithTag);

	float ClosestDistance = TNumericLimits<float>::Max();
	AActor* NearestActor = nullptr;
	for (AActor* ActorWithTag : ActorsWithTag)
	{
		if(Cast<ICombatInterface>(ActorWithTag) && !ICombatInterface::Execute_IsDead(ActorWithTag))
		{
			if (OwningPawn->GetDistanceTo(ActorWithTag) < ClosestDistance)
			{
				ClosestDistance = OwningPawn->GetDistanceTo(ActorWithTag);
				NearestActor = ActorWithTag;
			}
		}
	}
	UBTFunctionLibrary::SetBlackboardValueAsObject(this, TargetToFollowSelector, NearestActor);
	UBTFunctionLibrary::SetBlackboardValueAsFloat(this, DistanceToTargetSelector, ClosestDistance);
}
