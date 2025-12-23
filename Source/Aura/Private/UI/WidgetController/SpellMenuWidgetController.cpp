// SipAndCode


#include "UI/WidgetController/SpellMenuWidgetController.h"

#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/Data/AbilityInfo.h"
#include "Player/AuraPlayerState.h"

void USpellMenuWidgetController::BroadcastInitialValues()
{
	BroadcastAbilityInfo();

	GetAuraPS()->OnSpellPointsChangedDelegate.Broadcast(GetAuraPS()->GetSpellPoints());	
}

void USpellMenuWidgetController::BindCallbacksToDependencies()
{
	GetAuraASC()->AbilityStatusChanged.AddLambda([this](const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, int32 NewAbilityLevel)
	{
		if (AbilityInfo)
		{
			FAuraAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);
			Info.StatusTag = StatusTag;
			AbilityInfoDelegate.Broadcast(Info);
		}
	});

	GetAuraASC()->AbilityInputChanged.AddUObject(this, &USpellMenuWidgetController::AbilityInputUpdated);

	GetAuraPS()->OnSpellPointsChangedDelegate.AddLambda([this](int32 InPoints)
	{
		SpellPointsChangedDelegate.Broadcast(InPoints);
	});
}

void USpellMenuWidgetController::SpendSpellPoint(FGameplayTag AbilityTag)
{
	GetAuraASC()->ServerPutSpellPointIntoAbility(AbilityTag);
}

FAbilityDescriptions USpellMenuWidgetController::GetAbilityDescription(FGameplayTag AbilityTag)
{
	FString Description;
	FString NextLevelDesc;
	GetAuraASC()->GetDescriptionsByAbilityTag(AbilityTag, Description, NextLevelDesc);
	FAbilityDescriptions AbilityDescriptions = FAbilityDescriptions();
	AbilityDescriptions.AbilityDescription = Description;
	AbilityDescriptions.NextLevelDescription = NextLevelDesc;
	return AbilityDescriptions;
}

void USpellMenuWidgetController::EquipAbility(FGameplayTag AbilityTag, FGameplayTag InputTag)
{
	GetAuraASC()->ServerUpdateInputForAbility(AbilityTag, InputTag);
}

void USpellMenuWidgetController::AbilityInputUpdated(const FGameplayTag& AbilityTag, const FGameplayTag& InputTag, const FGameplayTag& StatusTag)
{
	if (AbilityInfo)
	{
		FAuraAbilityInfo Info = FAuraAbilityInfo();
		if (AbilityTag.MatchesTag(FAuraGameplayTags::Get().Ability_None))
		{
			Info.AbilityTag = AbilityTag;
			Info.InputTag = InputTag;
		}
		else
		{
			Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);
			Info.InputTag = InputTag;
			Info.StatusTag = StatusTag;
		}

		AbilityInfoDelegate.Broadcast(Info);
	}
}
