// SipAndCode


#include "AbilitySystem/AuraAbilitySystemComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "AbilitySystem/Abilities/AuraGameplayAbility.h"
#include "AbilitySystem/Data/AbilityInfo.h"
#include "Aura/AuraLogChannels.h"
#include "Interaction/PlayerInterface.h"

void UAuraAbilitySystemComponent::OnAbilityActorInfoSet()
{
	OnGameplayEffectAppliedDelegateToSelf.AddUObject(this, &UAuraAbilitySystemComponent::ClientEffectApplied);
}

void UAuraAbilitySystemComponent::GrantCharacterAbilities(TArray<TSubclassOf<UGameplayAbility>> Abilities)
{
	for (TSubclassOf<UGameplayAbility> Ability : Abilities)
	{
		FGameplayAbilitySpec GameplayAbilitySpec = FGameplayAbilitySpec(Ability, 1);
		if (const UAuraGameplayAbility* AuraGameplayAbility = Cast<UAuraGameplayAbility>(GameplayAbilitySpec.Ability))
		{
			GameplayAbilitySpec.DynamicAbilityTags.AddTag(AuraGameplayAbility->StartupInputTag);
			GameplayAbilitySpec.DynamicAbilityTags.AddTag(FAuraGameplayTags::Get().Ability_Status_Equipped);
			GiveAbility(GameplayAbilitySpec);
		}
	}
	bStartupAbilitiesGiven = true;
	AbilitiesGivenDelegate.Broadcast();
}

void UAuraAbilitySystemComponent::GrantCharacterPassiveAbilities(TArray<TSubclassOf<UGameplayAbility>> PassiveAbilities)
{
	for (TSubclassOf<UGameplayAbility> Ability : PassiveAbilities)
	{
		FGameplayAbilitySpec GameplayAbilitySpec = FGameplayAbilitySpec(Ability, 1);
		GiveAbilityAndActivateOnce(GameplayAbilitySpec);
	}
}

void UAuraAbilitySystemComponent::AbilityInputTagPressed(const FGameplayTag& InputTag)
{
	if(!InputTag.IsValid()) return;

	for(FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			AbilitySpecInputPressed(AbilitySpec);
			if (AbilitySpec.IsActive())
			{
				InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputPressed, AbilitySpec.Handle,
				AbilitySpec.ActivationInfo.GetActivationPredictionKey());
			}
		}
	}
}

void UAuraAbilitySystemComponent::AbilityInputTagHeld(const FGameplayTag& InputTag)
{
	if(!InputTag.IsValid()) return;
	FScopedAbilityListLock ActiveScopeLock(*this);
	for(FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			AbilitySpecInputPressed(AbilitySpec);
			if (!AbilitySpec.IsActive())
			{
				TryActivateAbility(AbilitySpec.Handle);
			}
		}
	}
}

void UAuraAbilitySystemComponent::AbilityInputTagReleased(const FGameplayTag& InputTag)
{
	if(!InputTag.IsValid()) return;

	for(FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag) && AbilitySpec.IsActive())
		{
			AbilitySpecInputReleased(AbilitySpec);
			//We need to call this so the input released function in gameplay ability blueprint works, look at electrocute GA
			InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, AbilitySpec.Handle,
				AbilitySpec.ActivationInfo.GetActivationPredictionKey());
		}
	}
}

void UAuraAbilitySystemComponent::ForEachAbility(const FForEachAbility& Delegate)
{
	/* Don't allow the the active abilities to change while we do this for loop*/
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!Delegate.ExecuteIfBound(AbilitySpec))
		{
			UE_LOG(LogAura, Error, TEXT("Failed to execute delegate in %hs"), __FUNCTION__);
		}
	}
}

FGameplayTag UAuraAbilitySystemComponent::GetAbilityTagFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	if (AbilitySpec.Ability)
	{
		for (FGameplayTag Tag : AbilitySpec.Ability.Get()->AbilityTags)
		{
			if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Ability"))))
			{
				return Tag;
			}
		}
	}
	UE_LOG(LogAura, Error, TEXT("Could not find an ability tag for gameplay spec "));
	return FGameplayTag();
}

FGameplayTag UAuraAbilitySystemComponent::GetInputTagFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	for(FGameplayTag Tag: AbilitySpec.DynamicAbilityTags)
	{
		if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("InputTag"))))
		{
			return Tag;
		}
	}
	return FGameplayTag();
}

FGameplayAbilitySpec* UAuraAbilitySystemComponent::GetSpecFromActiveAbilitiesByAbilityTag(
	const FGameplayTag& AbilityTag)
{
	//Lock active abilities so nothing gets added or removed while we do this operation
	FScopedAbilityListLock ActiveScopeLoc(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		for (FGameplayTag Tag : AbilitySpec.Ability.Get()->AbilityTags)
		{
			if (Tag.MatchesTag(AbilityTag))
			{
				return &AbilitySpec;
			}
		}
	}
	return nullptr;
}

FGameplayAbilitySpec* UAuraAbilitySystemComponent::GetSpecFromActiveAbilitiesByInputTag(const FGameplayTag& InputTag)
{
	FScopedAbilityListLock ActiveScopeLoc(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			return &AbilitySpec;
		}
	}
	return nullptr;
}

void UAuraAbilitySystemComponent::AddToAttributes(const FGameplayTag& AttributeTag)
{
	if (GetAvatarActor()->Implements<UPlayerInterface>())
	{
		if (IPlayerInterface::Execute_GetAttributePoints(GetAvatarActor()) > 0)
		{
			ServerAddToAttribute_Implementation(AttributeTag);
		}
	}
}

/* The way this function handles upgrading an attribue is the following:
 * We create a passive gameplay ability that listens to events. We used the same methodology for exp. We pass on an
 * event from this function with the attribute in the payload. The gameplay will listen for this event and upon
 * receiving it will do the required functionality. 
 */
void UAuraAbilitySystemComponent::ServerAddToAttribute_Implementation(const FGameplayTag& AttributeTag)
{
	FGameplayEventData Payload;
	Payload.EventTag = AttributeTag;
	Payload.EventMagnitude = 1.f;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetAvatarActor(), AttributeTag, Payload);

	if (GetAvatarActor()->Implements<UPlayerInterface>())
	{
		IPlayerInterface::Execute_AddToAttributePoints(GetAvatarActor(), -1);
	}
}

void UAuraAbilitySystemComponent::ServerPutSpellPointIntoAbility_Implementation(const FGameplayTag& AbilityTag)
{
	FGameplayAbilitySpec* AbilitySpec = GetSpecFromActiveAbilitiesByAbilityTag(AbilityTag);
	const FAuraGameplayTags GameplayTags = FAuraGameplayTags::Get();
	if (AbilitySpec != nullptr)
	{
		if (GetAvatarActor()->Implements<UPlayerInterface>())
		{
			IPlayerInterface::Execute_AddToSpellPoints(GetAvatarActor(), -1);
		}
		FGameplayTag StatusTag = GetStatusFromSpec(*AbilitySpec);
		if (AbilitySpec->DynamicAbilityTags.HasTag(GameplayTags.Ability_Status_Eligible))
		{
			AbilitySpec->DynamicAbilityTags.RemoveTag(GameplayTags.Ability_Status_Eligible);
			AbilitySpec->DynamicAbilityTags.AddTag(GameplayTags.Ability_Status_Unlocked);
			StatusTag = GameplayTags.Ability_Status_Unlocked;
		}
		else if (AbilitySpec->DynamicAbilityTags.HasTag(GameplayTags.Ability_Status_Unlocked) ||
			AbilitySpec->DynamicAbilityTags.HasTag(GameplayTags.Ability_Status_Equipped))
		{
			/* if we want to stop the ability and level it up if it's already active, we need to remove the ability and
			 * grant it again*/
			AbilitySpec->Level += 1;
		}
		ClientUpdateAbilityStatus(AbilityTag, StatusTag, AbilitySpec->Level);
	}
}

void UAuraAbilitySystemComponent::UnequipAbility(const FGameplayTag& NewInputTag, FGameplayAbilitySpec* CurrentSlottedAbilitySpec)
{
	CurrentSlottedAbilitySpec->DynamicAbilityTags.RemoveTag(NewInputTag);
	CurrentSlottedAbilitySpec->DynamicAbilityTags.RemoveTag(FAuraGameplayTags::Get().Ability_Status_Equipped);
	CurrentSlottedAbilitySpec->DynamicAbilityTags.AddTag(FAuraGameplayTags::Get().Ability_Status_Unlocked);
	MarkAbilitySpecDirty(*CurrentSlottedAbilitySpec);
	ClientUpdateAbilityStatus(GetAbilityTagFromSpec(*CurrentSlottedAbilitySpec), FAuraGameplayTags::Get().Ability_Status_Unlocked, CurrentSlottedAbilitySpec->Level);
}

bool UAuraAbilitySystemComponent::IsPassiveAbility(const FGameplayAbilitySpec* CurrentSlottedAbilitySpec) const
{
	UAbilityInfo* AbilityInfo = UAuraAbilitySystemLibrary::GetAbilityInfo(GetAvatarActor());
	FAuraAbilityInfo CurrentAbilityInformation = AbilityInfo->FindAbilityInfoForTag(GetAbilityTagFromSpec(*CurrentSlottedAbilitySpec));
;	return CurrentAbilityInformation.AbilityTypeTag.MatchesTagExact(FAuraGameplayTags::Get().Ability_Type_Passive);
}

void UAuraAbilitySystemComponent::ServerUpdateInputForAbility_Implementation(const FGameplayTag& AbilityTag,
                                                                             const FGameplayTag& NewInputTag)
{
	if(FGameplayAbilitySpec* AbilitySpec = GetSpecFromActiveAbilitiesByAbilityTag(AbilityTag))
	{
		FGameplayTag AbilityStatusTag = GetStatusFromSpec(*AbilitySpec);
		FGameplayTag currentInputTag = GetInputTagFromSpec(*AbilitySpec);
		if (FGameplayAbilitySpec* CurrentSlottedAbilitySpec = GetSpecFromActiveAbilitiesByInputTag(NewInputTag))
		{
			if (IsPassiveAbility(CurrentSlottedAbilitySpec))
			{
				PassiveAbilityDeactivated.Broadcast(GetAbilityTagFromSpec(*CurrentSlottedAbilitySpec));
				PassiveAbilityToggled.Broadcast(GetAbilityTagFromSpec(*CurrentSlottedAbilitySpec), false);
			}
			UnequipAbility(NewInputTag, CurrentSlottedAbilitySpec);
		}
		
		if (AbilityStatusTag.MatchesTag(FAuraGameplayTags::Get().Ability_Status_Equipped))
		{
			AbilitySpec->DynamicAbilityTags.RemoveTag(currentInputTag);
			AbilitySpec->DynamicAbilityTags.AddTag(NewInputTag);
			MarkAbilitySpecDirty(*AbilitySpec);
			ClientUpdateAbilityInput(AbilityTag, NewInputTag, AbilityStatusTag);
			ClientUpdateAbilityInput(FAuraGameplayTags::Get().Ability_None, currentInputTag, AbilityStatusTag);
		}
		if (AbilityStatusTag.MatchesTag(FAuraGameplayTags::Get().Ability_Status_Unlocked))
		{
			AbilitySpec->DynamicAbilityTags.AddTag(NewInputTag);
			AbilitySpec->DynamicAbilityTags.RemoveTag(FAuraGameplayTags::Get().Ability_Status_Unlocked);
			AbilitySpec->DynamicAbilityTags.AddTag(FAuraGameplayTags::Get().Ability_Status_Equipped);
			if (IsPassiveAbility(AbilitySpec))
			{
				TryActivateAbility(AbilitySpec->Handle, true);
				PassiveAbilityToggled.Broadcast(GetAbilityTagFromSpec(*AbilitySpec), true);
			}
			MarkAbilitySpecDirty(*AbilitySpec);
			ClientUpdateAbilityInput(AbilityTag, NewInputTag, FAuraGameplayTags::Get().Ability_Status_Equipped);
		}
	}
}

void UAuraAbilitySystemComponent::UpdateAbilityStatuses(int32 Level)
{
	UAbilityInfo* AbilityInfo = UAuraAbilitySystemLibrary::GetAbilityInfo(GetAvatarActor());
	for (const FAuraAbilityInfo& Info : AbilityInfo->AbilityInformation)
	{
		if (!Info.AbilityTag.IsValid()) continue;
		if (Level < Info.LevelRequirement) continue;
		if (GetSpecFromActiveAbilitiesByAbilityTag(Info.AbilityTag) == nullptr)
		{
			FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Info.Ability, 1);
			AbilitySpec.DynamicAbilityTags.AddTag(FAuraGameplayTags::Get().Ability_Status_Eligible);
			GiveAbility(AbilitySpec);
			//This makes it so this change is replicated immediately rather than waiting until next update
			MarkAbilitySpecDirty(AbilitySpec);
			ClientUpdateAbilityStatus(Info.AbilityTag, FAuraGameplayTags::Get().Ability_Status_Eligible, 1);
		}
	}
}

bool UAuraAbilitySystemComponent::GetDescriptionsByAbilityTag(const FGameplayTag& AbilityTag, FString& OutDescription,
	FString& OutNextLevelDescription)
{
	if (FGameplayAbilitySpec* AbilitySpec = GetSpecFromActiveAbilitiesByAbilityTag(AbilityTag))
	{
		if (UAuraGameplayAbility* AuraAbility = Cast<UAuraGameplayAbility>(AbilitySpec->Ability))
		{
			OutDescription = AuraAbility->GetDescription(AbilitySpec->Level);
			OutNextLevelDescription = AuraAbility->GetNextLevelDescription(AbilitySpec->Level + 1);
			return true;
		}
	}
	//Ability is locked
	const UAbilityInfo* AbilityInfo = UAuraAbilitySystemLibrary::GetAbilityInfo(GetAvatarActor());
	OutDescription = UAuraGameplayAbility::GetLockedDescription(AbilityInfo->FindAbilityInfoForTag(AbilityTag).LevelRequirement);
	OutNextLevelDescription = FString();
	return false;
}

void UAuraAbilitySystemComponent::OnRep_ActivateAbilities()
{
	Super::OnRep_ActivateAbilities();
	/* Replicate startup abilities given to the character to the client. We only want this to happen once hence we
	 * use the boolean check.
	 */
	if (!bStartupAbilitiesGiven)
	{
		bStartupAbilitiesGiven = true;
		AbilitiesGivenDelegate.Broadcast();
	}
}

void UAuraAbilitySystemComponent::ClientUpdateAbilityInput_Implementation(const FGameplayTag& AbilityTag,
	const FGameplayTag& InputTag, const FGameplayTag& StatusTag)
{
	AbilityInputChanged.Broadcast(AbilityTag, InputTag, StatusTag);
}

void UAuraAbilitySystemComponent::ClientUpdateAbilityStatus_Implementation(const FGameplayTag& AbilityTag,
                                                                           const FGameplayTag& StatusTag, int32 AbilityLevel)
{
	AbilityStatusChanged.Broadcast(AbilityTag, StatusTag, AbilityLevel);
}

void UAuraAbilitySystemComponent::ClientEffectApplied_Implementation(UAbilitySystemComponent* AbilitySystemComponent,
                                                                     const FGameplayEffectSpec& GameplayEffectSpec, FActiveGameplayEffectHandle EffectHandle)
{
	FGameplayTagContainer TagContainer;
	GameplayEffectSpec.GetAllAssetTags(TagContainer);
	EffectAssetTags.Broadcast(TagContainer);
}
