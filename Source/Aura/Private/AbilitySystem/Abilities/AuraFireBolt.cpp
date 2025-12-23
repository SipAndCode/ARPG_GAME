// SipAndCode
#include "AbilitySystem/Abilities/AuraFireBolt.h"
#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "Actor/AuraProjectile.h"
#include "Interaction/CombatInterface.h"

FString UAuraFireBolt::GetDescription(int32 Level)
{
	float ManaCost = FMath::Abs(GetManaCost(Level));
	float Cooldown = GetAbilityCooldown(Level);
	const int32 ScaledDamage = Damage.GetValueAtLevel(GetAbilityLevel());
	return FString::Printf(TEXT(
		"<Title>Fire Bolt</> \n"
		//Level
		"<Small>Level: </><Level>%d</> \n"
		//Mana Cost
		"<Small>Mana Cost : </><ManaCost>%.1f</> \n"
		//Cooldown
		"<Small>Cooldown : </><Cooldown>%.1f</> \n \n"
		//Number of Fireballs
		"<Default>Launches %d bolts of fire, exploding on impact and dealing: </> "
		//Damoojes
		"<Damage>%d</> "
		"<Default> fire damage with a chance to burn </> \n "),
		Level,
		ManaCost,
		Cooldown,
		Level,
		ScaledDamage);
}

FString UAuraFireBolt::GetNextLevelDescription(int32 Level)
{
	return GetDescription(Level);
}

void UAuraFireBolt::SpawnFirebolts(UPARAM(ref) const FVector& ProjectileTargetLocation, const FGameplayTag& SocketTag, bool bOverridePitch, float PitchOverride)
{
	const bool bIsServer = GetAvatarActorFromActorInfo()->HasAuthority();
	if (!bIsServer) return;

	const FVector SpawnSocketLocation = ICombatInterface::Execute_GetCombatSocketLocation(GetAvatarActorFromActorInfo(), SocketTag);

	FRotator Rotation = (ProjectileTargetLocation - SpawnSocketLocation).Rotation();
	if (bOverridePitch) Rotation.Pitch = PitchOverride;
	const FVector Forward = Rotation.Vector();
	NumberOfProjectiles = GetAbilityLevel();

	if (NumberOfProjectiles > 1)
	{
		TArray<FRotator> ProjectileRotations = UAuraAbilitySystemLibrary::CalculateEvenlySpacedRotators(Forward, FVector::UpVector, 90.f, NumberOfProjectiles);
		for (FRotator ProjectileRotation : ProjectileRotations)
		{
			FTransform SpawnTransform;
			SpawnTransform.SetLocation(SpawnSocketLocation);
			SpawnTransform.SetRotation(ProjectileRotation.Quaternion());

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
	}
	else
	{
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(SpawnSocketLocation);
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
}

