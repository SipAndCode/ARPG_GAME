// SipAndCode

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/AuraDamageGameplayAbility.h"
#include "AuraElectrocuteAbility.generated.h"

/**
 * 
 */
UCLASS()
class AURA_API UAuraElectrocuteAbility : public UAuraDamageGameplayAbility
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void StoreMouseDataInfo(const FHitResult& HitResult);

	UFUNCTION(BlueprintCallable)
	void StoreOwnerData();

	UFUNCTION(BlueprintCallable)
	void TraceFirstTarget(const FVector& TargetLocation);

	UFUNCTION(BlueprintCallable)
	void FindAdditionalActors(TArray<AActor*>& OutAdditionalActors);

	UFUNCTION(BlueprintImplementableEvent)
	void PrimaryTargetDied(AActor* DeadActor);

	UFUNCTION(BlueprintImplementableEvent)
	void ChainedTargetDied(AActor* DeadActor);

protected:

	UPROPERTY(BlueprintReadWrite, Category= "Electrocute")
	FVector MouseHitLocation;

	UPROPERTY(BlueprintReadWrite, Category = "Electrocute")
	TObjectPtr<AActor> MouseHitActor;

	UPROPERTY(BlueprintReadWrite, Category = "Electrocute")
	TObjectPtr<APlayerController> OwnerPlayerController;

	UPROPERTY(BlueprintReadWrite, Category = "Electrocute")
	TObjectPtr<ACharacter> OwnerCharacter;

};
