// SipAndCode

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "IInteractInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UIInteractInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class AURA_API IIInteractInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	// the 0 means that it has to be implemented 
	virtual void HighlightActor() = 0;
	virtual void UnHighlightActor() = 0;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	AActor* GetCombatTarget() const;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void SetCombatTarget(AActor* InCombatTarget);
};
