// SipAndCode


#include "AbilitySystem/AsyncTasks/ListenCooldownChange.h"
#include "AbilitySystemComponent.h"

UListenCooldownChange* UListenCooldownChange::ListenCooldownChange(UAbilitySystemComponent* AbilitySystemComponent,
	const FGameplayTag& CooldownTag)
{
	UListenCooldownChange* ListenCooldownChange = NewObject<UListenCooldownChange>();
	ListenCooldownChange->ASC = AbilitySystemComponent;
	ListenCooldownChange->AbilityCooldownTag = CooldownTag;
	
	if (!IsValid(AbilitySystemComponent) || !CooldownTag.IsValid())
	{
		ListenCooldownChange->EndTask();
		return nullptr;
	}

	/* 
	 * To know when a cooldown has ended (Cooldown Tag has been removed)
	 */
	AbilitySystemComponent->RegisterGameplayTagEvent(CooldownTag, EGameplayTagEventType::NewOrRemoved)
	.AddUObject(ListenCooldownChange, &UListenCooldownChange::CooldownTagChanged);

	// To know when a cooldown effect has been applied
	AbilitySystemComponent->OnActiveGameplayEffectAddedDelegateToSelf
	.AddUObject(ListenCooldownChange, &UListenCooldownChange::OnActiveEffectAdded);
	
	return ListenCooldownChange;
}

void UListenCooldownChange::EndTask()
{
	if (!IsValid(ASC)) return;
	ASC->RegisterGameplayTagEvent(AbilityCooldownTag, EGameplayTagEventType::NewOrRemoved).RemoveAll(this);

	SetReadyToDestroy();
	MarkAsGarbage();
}

void UListenCooldownChange::CooldownTagChanged(const FGameplayTag InCooldownTag, int32 NewCount)
{
	if (NewCount == 0)
	{
		CooldownEnd.Broadcast(0.f);
	}
}

void UListenCooldownChange::OnActiveEffectAdded(UAbilitySystemComponent* TargetASC,
	const FGameplayEffectSpec& SpecApplied, FActiveGameplayEffectHandle ActiveEffectHandle)
{
	FGameplayTagContainer AssetTags;
	SpecApplied.GetAllAssetTags(AssetTags);

	FGameplayTagContainer GrantedTags;
	SpecApplied.GetAllGrantedTags(GrantedTags);

	if (AssetTags.HasTagExact(AbilityCooldownTag) || GrantedTags.HasTagExact(AbilityCooldownTag))
	{
		FGameplayEffectQuery GameplayEffectQuery = FGameplayEffectQuery::MakeQuery_MatchAllOwningTags(AbilityCooldownTag.GetSingleTagContainer());
		//Get the time remaining for the gameplay effect associated with the gametag. This should be only 1 but this has the possibility to have multiple
		TArray<float> TimesRemaining = ASC->GetActiveEffectsTimeRemaining(GameplayEffectQuery);

		//We can just take the first element since there should only be one
		if (TimesRemaining.Num() < 1) return;
		float CooldownTimeRemaining = TimesRemaining[0];
		CooldownStart.Broadcast(CooldownTimeRemaining);
	}
}
