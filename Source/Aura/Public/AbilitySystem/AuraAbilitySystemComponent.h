// SipAndCode

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AuraAbilitySystemComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FEffectAssetTags, const FGameplayTagContainer&);
/* This delegate is called whenever an ability is given to a character*/
DECLARE_MULTICAST_DELEGATE(FAbilitiesGiven);
DECLARE_DELEGATE_OneParam(FForEachAbility, const FGameplayAbilitySpec&);
DECLARE_MULTICAST_DELEGATE_ThreeParams(FAbilityStatusChanged, const FGameplayTag& /*Ability Tag*/, const FGameplayTag& /*Status Tag*/, int32 /* Ability Level */);
DECLARE_MULTICAST_DELEGATE_ThreeParams(FAbilityInputChanged, const FGameplayTag& /*Ability Tag*/, const FGameplayTag& /* Ability Input Tag */, const FGameplayTag& /* Ability Status */);
DECLARE_MULTICAST_DELEGATE_OneParam(FPassiveAbilityDeactivated, const FGameplayTag& /*Ability Tag*/);
DECLARE_MULTICAST_DELEGATE_TwoParams(FPassiveAbilityToggled, const FGameplayTag&, bool); /* This event is used to activate niagara component associated with passives*/
/**
 * 
 */
UCLASS()
class AURA_API UAuraAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	//function to bind delegates
	void OnAbilityActorInfoSet();
	FEffectAssetTags EffectAssetTags;
	FAbilitiesGiven AbilitiesGivenDelegate;
	FAbilityStatusChanged AbilityStatusChanged;
	FAbilityInputChanged AbilityInputChanged;
	FPassiveAbilityDeactivated PassiveAbilityDeactivated;
	FPassiveAbilityToggled PassiveAbilityToggled;
	
	void GrantCharacterAbilities(TArray<TSubclassOf<UGameplayAbility>> Abilities);
	void GrantCharacterPassiveAbilities(TArray<TSubclassOf<UGameplayAbility>> PassiveAbilities);
	/*this boolean is to take care of race condition*/
	bool bStartupAbilitiesGiven = false;

	void AbilityInputTagPressed(const FGameplayTag& InputTag);
	void AbilityInputTagHeld(const FGameplayTag& InputTag);
	void AbilityInputTagReleased(const FGameplayTag& InputTag);
	void ForEachAbility(const FForEachAbility& Delegate);

	static FGameplayTag GetAbilityTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);
	static FGameplayTag GetInputTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);
	static FGameplayTag GetStatusFromSpec(const FGameplayAbilitySpec& AbilitySpec);
	FGameplayAbilitySpec* GetSpecFromActiveAbilitiesByAbilityTag(const FGameplayTag& AbilityTag);
	FGameplayAbilitySpec* GetSpecFromActiveAbilitiesByInputTag(const FGameplayTag& InputTag);
	/* This function happens on client. Once client upgrades an attribute it needs to tell the server because
	 * only server should be able to "upgrade" the attribute. That's why we make an RPC down below.
	 */
	void AddToAttributes(const FGameplayTag& AttributeTag);

	UFUNCTION(Server, Reliable)
	void ServerAddToAttribute(const FGameplayTag& AttributeTag);

	UFUNCTION(Server, Reliable)
	void ServerPutSpellPointIntoAbility(const FGameplayTag& AbilityTag);

	UFUNCTION(Server, Reliable)
	void ServerUpdateInputForAbility(const FGameplayTag& AbilityTag, const FGameplayTag& NewInputTag);

	
	void UpdateAbilityStatuses(int32 Level);

	bool GetDescriptionsByAbilityTag(const FGameplayTag& AbilityTag, FString& OutDescription, FString& OutNextLevelDescription);
protected:

	/* Activate Abilities runs on servers. This is function that replicates to the client.*/
	virtual void OnRep_ActivateAbilities() override;
	//callback function when an effect is applied to self
	//this function is run on server side only, when we add Client Reliable it means to replicate to clients
	UFUNCTION(Client, Reliable)
	void ClientEffectApplied(UAbilitySystemComponent* AbilitySystemComponent,
	const FGameplayEffectSpec& GameplayEffectSpec, FActiveGameplayEffectHandle EffectHandle);

	UFUNCTION(Client, Reliable)
	void ClientUpdateAbilityStatus(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, int32 AbilityLevel);

	UFUNCTION(Client, Reliable)
	void ClientUpdateAbilityInput(const FGameplayTag& AbilityTag, const FGameplayTag& InputTag, const FGameplayTag& StatusTag);

private:
	void UnequipAbility(const FGameplayTag& NewInputTag, FGameplayAbilitySpec* CurrentSlottedAbilitySpec);
	bool IsPassiveAbility(const FGameplayAbilitySpec* CurrentSlottedAbilitySpec) const;
};

inline FGameplayTag UAuraAbilitySystemComponent::GetStatusFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	for (FGameplayTag StatusTag : AbilitySpec.DynamicAbilityTags)
	{
		if (StatusTag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Ability.Status"))))
		{
			return StatusTag;
		}
	}
	return FGameplayTag();
}
