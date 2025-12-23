// SipAndCode

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NiagaraComponent.h"
#include "PassiveAbilityNiagaraComponent.generated.h"

/**
 * 
 */
UCLASS()
class AURA_API UPassiveAbilityNiagaraComponent : public UNiagaraComponent
{
	GENERATED_BODY()

public:
	UPassiveAbilityNiagaraComponent();

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag PassiveSpellTag;

protected:
	virtual void BeginPlay() override;
	void OnPassiveToggled(const FGameplayTag& AbilityTag, bool bActivate);
};
