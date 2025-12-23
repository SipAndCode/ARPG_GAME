// SipAndCode


#include "UI/WidgetController/OverlayWidgetController.h"

#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystem/Data/AbilityInfo.h"
#include "AbilitySystem/Data/LevelUpInfo.h"
#include "Player/AuraPlayerState.h"

void UOverlayWidgetController::BroadcastInitialValues()
{
	OnHealthChanged.Broadcast(GetAuraAS()->GetHealth());
	OnMaxHealthChanged.Broadcast(GetAuraAS()->GetMaxHealth());
	OnManaChanged.Broadcast(GetAuraAS()->GetMana());
	OnMaxManaChanged.Broadcast(GetAuraAS()->GetMaxMana());
}

void UOverlayWidgetController::BindCallbacksToDependencies()
{
	GetAuraPS()->OnXPChangedDelegate.AddUObject(this, &UOverlayWidgetController::OnXPChanged);
	GetAuraPS()->OnLevelChangedDelegate.AddLambda(
		[this](int32 NewLevel)
		{
			OnLevelChangedDelegate.Broadcast(NewLevel);
		})
;	
	//This will make it so the HealthChanged function is called whenever the health attribute changes
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetAuraAS()->GetHealthAttribute())
	                      .AddLambda(
		                      [this](const FOnAttributeChangeData Data)
		                      {
			                      OnHealthChanged.Broadcast(Data.NewValue);
		                      }
	                      );

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetAuraAS()->GetMaxHealthAttribute())
						  .AddLambda(
							  [this](const FOnAttributeChangeData Data)
							  {
								  OnMaxHealthChanged.Broadcast(Data.NewValue);
							  }
						  );

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetAuraAS()->GetManaAttribute())
						  .AddLambda(
							  [this](const FOnAttributeChangeData Data)
							  {
								  OnManaChanged.Broadcast(Data.NewValue);
							  }
						  );

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAttributeSet->GetMaxManaAttribute())
						  .AddLambda(
							  [this](const FOnAttributeChangeData Data)
							  {
								  OnMaxManaChanged.Broadcast(Data.NewValue);
							  }
						  );

	if (GetAuraASC() )
	{
		/* There are 2 possible scenarios here. 1) We will bind to the ASC first and when the ASC gives the abilities we are okay
		 * 2) The ASC gives the abilities before we bind   --> we need to code in a way to handle both cases
		 */
		if (GetAuraASC()->bStartupAbilitiesGiven)
		{
			BroadcastAbilityInfo();
		}
		else
		{
			GetAuraASC()->AbilitiesGivenDelegate.AddUObject(this, &UOverlayWidgetController::BroadcastAbilityInfo);
		}

		GetAuraASC()->AbilityInputChanged.AddUObject(this, &UOverlayWidgetController::AbilityInputUpdated);
		
		GetAuraASC()->EffectAssetTags.AddLambda(
		[this](FGameplayTagContainer TagContainer)
		{
			const FGameplayTag UIMessageTag = FGameplayTag::RequestGameplayTag(FName("UIMessage"));
			for (FGameplayTag Tag : TagContainer)
			{
				//only broadcast to widgets if it's a ui widget game tag. 
				if (Tag.MatchesTag(UIMessageTag))
				{
					checkf(MessageWidgetDataTable, TEXT("This must be set in OverlayWidgetController"))
					const FUIGameTagWidgetRow* WidgetRow = GetDataTableRowByTag<FUIGameTagWidgetRow>(MessageWidgetDataTable,Tag);
					MessageWidgetRowDelegate.Broadcast(*WidgetRow);
				}
			}
		}
	);
	}
	
}


void UOverlayWidgetController::AbilityInputUpdated(const FGameplayTag& AbilityTag, const FGameplayTag& InputTag,
	const FGameplayTag& StatusTag)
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

void UOverlayWidgetController::OnXPChanged(int32 NewXP)
{
	/* We need to calculate the percentage to show on the xp bar in the UI. To do so we need the the MAX XP from
	 * previous level and the max XP at the current level. We also need to subtract current XP from the MAX XP from
	 * previous level to get the progress.
	 */

	const ULevelUpInfo* LevelUpInfo = GetAuraPS()->LevelUpInfo;
	const int32 CurrentLevel = LevelUpInfo->FindLevelForXp(NewXP);

	if (CurrentLevel > 0 && CurrentLevel < LevelUpInfo->LevelUpInformation.Num())
	{
		const int32 XPRequiredForPreviousLevel = LevelUpInfo->LevelUpInformation[CurrentLevel - 1].LevelUpRequirement;
		const int32 DeltaXP = LevelUpInfo->LevelUpInformation[CurrentLevel].LevelUpRequirement -
			XPRequiredForPreviousLevel;
		const int32 TotalXPAccumulatedAtThisLevel = NewXP - XPRequiredForPreviousLevel;
		const float XPPercent = static_cast<float>(TotalXPAccumulatedAtThisLevel) / static_cast<float>(DeltaXP);
		OnXPChangedDelegate.Broadcast(XPPercent);
	}
}

