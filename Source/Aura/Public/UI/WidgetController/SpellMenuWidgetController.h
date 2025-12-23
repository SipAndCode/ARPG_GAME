// SipAndCode

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/AuraWidgetController.h"
#include "SpellMenuWidgetController.generated.h"

USTRUCT(BlueprintType)
struct FAbilityDescriptions
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FString AbilityDescription = FString();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FString NextLevelDescription = FString();
};
/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class AURA_API USpellMenuWidgetController : public UAuraWidgetController
{
	GENERATED_BODY()

public:

	virtual void BroadcastInitialValues() override;
	virtual void BindCallbacksToDependencies() override;

	UPROPERTY(BlueprintAssignable, Category="GAS|SpellPoints")
	FOnStateChangedSignature SpellPointsChangedDelegate;

	UFUNCTION(BlueprintCallable)
	void SpendSpellPoint(FGameplayTag AbilityTag);

	UFUNCTION(BlueprintCallable)
	FAbilityDescriptions GetAbilityDescription(FGameplayTag AbilityTag);

	UFUNCTION(BlueprintCallable)
	void EquipAbility(FGameplayTag AbilityTag, FGameplayTag InputTag);

protected:
	void AbilityInputUpdated(const FGameplayTag& AbilityTag, const FGameplayTag& InputTag, const FGameplayTag& StatusTag);
	
};
