// SipAndCode


#include "AbilitySystem/Abilities/AuraProjectileSpell.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AuraGameplayTags.h"
#include "Actor/AuraProjectile.h"
#include "Interaction/CombatInterface.h"

void UAuraProjectileSpell::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                           const FGameplayAbilityActorInfo* ActorInfo,
                                           const FGameplayAbilityActivationInfo ActivationInfo,
                                           const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UAuraProjectileSpell::SpawnProjectile(const FVector& TargetLocation)
{
	//we want to allow this on server and replicate to clients
	const bool bIsServer = GetAvatarActorFromActorInfo()->HasAuthority();
	if (!bIsServer) return;
	if (ICombatInterface::Execute_IsDead(GetAvatarActorFromActorInfo())) return;

	//to get the transform location we want the tip of our staff(weapon)
	//however we don't want to have direct dependency with auracharacter itself
	//instead we will add a function in combat interface.

	FVector WeaponSocketLocation = ICombatInterface::Execute_GetCombatSocketLocation(
		GetAvatarActorFromActorInfo(), FAuraGameplayTags::Get().CombatSocket_Weapon);

	FTransform SpawnTransform;
	SpawnTransform.SetLocation(WeaponSocketLocation);
	FRotator Rotation = (TargetLocation - WeaponSocketLocation).Rotation();
	SpawnTransform.SetRotation(Rotation.Quaternion());

	//Spawn actor deferred is used to give us time to add gameplay effects to the projectile before spawning it
	//with the FinishSpawning function.
	AAuraProjectile* Projectile = GetWorld()->SpawnActorDeferred<AAuraProjectile>(ProjectileClass,
		SpawnTransform,
		GetOwningActorFromActorInfo(),
		Cast<APawn>(GetOwningActorFromActorInfo()),
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

	Projectile->DamageEffectParams = MakeDamageEffectParamsFromClassDefaults();
	Projectile->FinishSpawning(SpawnTransform);
}
