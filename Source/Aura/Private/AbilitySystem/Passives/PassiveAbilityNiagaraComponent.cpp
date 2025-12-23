// SipAndCode


#include "AbilitySystem/Passives/PassiveAbilityNiagaraComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "Interaction/CombatInterface.h"

UPassiveAbilityNiagaraComponent::UPassiveAbilityNiagaraComponent()
{
	bAutoActivate = false;
}

void UPassiveAbilityNiagaraComponent::BeginPlay()
{
	Super::BeginPlay();

	/* Over here we try to bind to the Ability System Component of the owner, but it's possible that it may not be set yet
	 * That's why if it's not set we bind to a delegate to know when it is set*/
	if (UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner())))
	{
		AuraASC->PassiveAbilityToggled.AddUObject(this, &UPassiveAbilityNiagaraComponent::OnPassiveToggled);
	}
	else if (ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetOwner()))
	{
		CombatInterface->GetOnASCRegisteredDelegate().AddLambda([this](UAbilitySystemComponent* ASC)
		{
			if (UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(ASC))
			{
				AuraASC->PassiveAbilityToggled.AddUObject(this, &UPassiveAbilityNiagaraComponent::OnPassiveToggled);
			}
		});
	}
}

void UPassiveAbilityNiagaraComponent::OnPassiveToggled(const FGameplayTag& AbilityTag, bool bActivate)
{
	if (PassiveSpellTag.MatchesTagExact(AbilityTag))
	{
		if (bActivate && !IsActive())
		{
			Activate();
		}
		else
		{
			Deactivate();
		}
	}
}
