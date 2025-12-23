// SipAndCode


#include "AbilitySystem/ExecCalc/ExecCalc_Damage.h"

#include "AbilitySystemComponent.h"
#include "AuraAbilitySystemTypes.h"
#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystem/Data/CharacterClassInfo.h"
#include "Interaction/CombatInterface.h"

/* Define a struct that has all the attributes that we want to capture for our exec. We will use Macros defined
 * by GAS developers to declare and define these attributes.
 */

struct AuraDamageStatics
{

	DECLARE_ATTRIBUTE_CAPTUREDEF(Armor);
	DECLARE_ATTRIBUTE_CAPTUREDEF(BlockChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(ArmorPenetration);

	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitResistance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitDamage);

	DECLARE_ATTRIBUTE_CAPTUREDEF(FireResistance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(LightningResistance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(ArcaneResistance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(PhysicalResistance);

	TMap<FGameplayTag, FGameplayEffectAttributeCaptureDefinition> ResistanceGameplayTagCaptureDefMap;
	
	AuraDamageStatics()
	{
		/* First argument : what class to get the attribute from
		 * second argument: name of the attribute
		 * third argument: which actor to get the attribute from
		 * fourth argument: snapshot or not
		 */
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, Armor, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, BlockChance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, CriticalHitResistance, Target, false);
		
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, ArmorPenetration, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, CriticalHitChance, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, CriticalHitDamage, Source, false);

		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, FireResistance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, LightningResistance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, ArcaneResistance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, PhysicalResistance, Target, false);

		/* Create a map from gameplay tag to resistance capture def*/
		const FAuraGameplayTags& Tags = FAuraGameplayTags::Get();
		ResistanceGameplayTagCaptureDefMap.Add(Tags.Attribute_Resistance_Fire, FireResistanceDef);
		ResistanceGameplayTagCaptureDefMap.Add(Tags.Attribute_Resistance_Arcane, ArcaneResistanceDef);
		ResistanceGameplayTagCaptureDefMap.Add(Tags.Attribute_Resistance_Lightning, LightningResistanceDef);
		ResistanceGameplayTagCaptureDefMap.Add(Tags.Attribute_Resistance_Physical, PhysicalResistanceDef);
	}
};

/* Define a static getter for our struct we want it to a be single one */
static const AuraDamageStatics& DamageStatics()
{
	static AuraDamageStatics DStatics;
	return DStatics;
}

struct FCapturedAttributesMagnitude
{
	FCapturedAttributesMagnitude(){}

	float TargetArmor = 0.f;
	float TargetBlockChance = 0.f;
	float TargetCriticalHitResistance = 0.f;

	float ArmorPenetration = 0.f;
	float CriticalHitChance = 0.f;
	float CriticalHitDamage = 0.f;
	
};
/* Add all the attributes we want to capture here into this array */
UExecCalc_Damage::UExecCalc_Damage()
{
	RelevantAttributesToCapture.Add(DamageStatics().ArmorDef);
	RelevantAttributesToCapture.Add(DamageStatics().ArmorPenetrationDef);
	RelevantAttributesToCapture.Add(DamageStatics().BlockChanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitResistanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitChanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitDamageDef);
	RelevantAttributesToCapture.Add(DamageStatics().FireResistanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().ArcaneResistanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().LightningResistanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().PhysicalResistanceDef);
}

void UExecCalc_Damage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
                                              FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	//Initialize all needed classes/data to be able to do damage calculations
	const UAbilitySystemComponent* SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();
	const UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();

	AActor* SourceAvatar = SourceASC ? SourceASC->GetAvatarActor() : nullptr;
	AActor* TargetAvatar = TargetASC ? TargetASC->GetAvatarActor() : nullptr;

	int32 SourcePlayerLevel = 1;
	if (SourceAvatar->Implements<UCombatInterface>())
	{
		SourcePlayerLevel = ICombatInterface::Execute_GetPlayerLevel(SourceAvatar);
	}

	int32 TargetPlayerLevel = 1;
	if (TargetAvatar->Implements<UCombatInterface>())
	{
		TargetPlayerLevel = ICombatInterface::Execute_GetPlayerLevel(TargetAvatar);
	}

	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	FGameplayEffectContextHandle EffectContextHandle = Spec.GetContext();

	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags = SourceTags;
	EvaluateParameters.TargetTags = TargetTags;
	

	/* In the below code we access our captured attribute Armor defined above and store it's value in
	 * local value armor.
	 */
	
	FCapturedAttributesMagnitude CapturedAttributesMagnitude = GetCapturedAttributesMagnitude(EvaluateParameters, ExecutionParams);

	/* Do calculations needed here. Make sure to clamp here if clamping is needed*/

	/* Get all damage coefficients from curve table*/
	UCurveTable* DamageCoefficientCurveTable = UAuraAbilitySystemLibrary::GetCharacterClassInfo(SourceAvatar)->DamageCoefficientCurveTable;

	float ArmorPenCoefficient = DamageCoefficientCurveTable->FindCurve(FName("ArmorPenetration"), FString())->
	Eval(SourcePlayerLevel);
	
	FRealCurve* ArmorCurve = DamageCoefficientCurveTable->FindCurve(FName("EffectiveArmor"), FString());
	float ArmorCoefficient = ArmorCurve->Eval(TargetPlayerLevel);
	float CriticalHitResistanceCoefficient = DamageCoefficientCurveTable->FindCurve(FName("CriticalHitResistance"), FString())->
	Eval(SourcePlayerLevel);

	bool bIsCritical = FMath::RandRange(0,100) <= (CapturedAttributesMagnitude.CriticalHitChance - (CapturedAttributesMagnitude.TargetCriticalHitResistance * CriticalHitResistanceCoefficient)) ? true : false;
	UAuraAbilitySystemLibrary::SetIsCriticalHit(EffectContextHandle, bIsCritical);

	/* See if debuff is applied */

	DetermineDebuff(ExecutionParams, Spec, EvaluateParameters, AuraDamageStatics().ResistanceGameplayTagCaptureDefMap);

	/*
	 * Calculate damage of each type and subtract resisted damage.
	 */
	float Damage = 0.f;
	for (auto& Pair : FAuraGameplayTags::Get().DamageTypeToDamageResistanceMap)
	{
		FGameplayTag DamageTag = Pair.Key;
		FGameplayTag ResistanceTag = Pair.Value;
		checkf(AuraDamageStatics().ResistanceGameplayTagCaptureDefMap.Contains(ResistanceTag),
			TEXT("TagsToCaptureDefs doesn't contain Tag: [%s] in ExecCalc_Damage"), *ResistanceTag.ToString());

		float Resistance = 0.f;
		const FGameplayEffectAttributeCaptureDefinition ResistanceCaptureDefinition = AuraDamageStatics().ResistanceGameplayTagCaptureDefMap[ResistanceTag];
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(ResistanceCaptureDefinition, EvaluateParameters, Resistance);
		Resistance = FMath::Clamp(Resistance, -50.f, 75.f);
		
		Damage += Spec.GetSetByCallerMagnitude(DamageTag);
		Damage *= (100 - Resistance) / 100 ;
	}

	if (bIsCritical)
	{
		float BonusCritDamage = Damage * (2 + CapturedAttributesMagnitude.CriticalHitDamage);
		Damage += BonusCritDamage;
	}
	
	bool bBlocked = FMath::RandRange(0,100) <= CapturedAttributesMagnitude.TargetBlockChance ? true : false;
	UAuraAbilitySystemLibrary::SetIsBlockedHit(EffectContextHandle, bBlocked);
	Damage = bBlocked ? Damage /= 2 : Damage; 

	const float EffectiveTargetArmor = CapturedAttributesMagnitude.TargetArmor * ((100 - CapturedAttributesMagnitude.ArmorPenetration * ArmorPenCoefficient) / 100.f);

	Damage *=  (100 - EffectiveTargetArmor * ArmorCoefficient) / 100.f;
	
	/* Now we add what attributes we want to change to the OutExecutionOutput*/
	const FGameplayModifierEvaluatedData EvaluatedData(UAuraAttributeSet::GetIncomingDamageAttribute(), EGameplayModOp::Additive, Damage);
	OutExecutionOutput.AddOutputModifier(EvaluatedData);
}

FCapturedAttributesMagnitude UExecCalc_Damage::GetCapturedAttributesMagnitude(const FAggregatorEvaluateParameters& EvaluateParameters, const FGameplayEffectCustomExecutionParameters& ExecutionParams)
{
	FCapturedAttributesMagnitude CapturedAttributesMagnitude;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().ArmorDef, EvaluateParameters, CapturedAttributesMagnitude.TargetArmor);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().BlockChanceDef, EvaluateParameters, CapturedAttributesMagnitude.TargetBlockChance);
	//avoid negative values for now
	CapturedAttributesMagnitude.TargetBlockChance = FMath::Max<float>(CapturedAttributesMagnitude.TargetBlockChance, 0.f);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().CriticalHitResistanceDef, EvaluateParameters, CapturedAttributesMagnitude.TargetCriticalHitResistance);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().ArmorPenetrationDef, EvaluateParameters, CapturedAttributesMagnitude.ArmorPenetration);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().CriticalHitChanceDef, EvaluateParameters, CapturedAttributesMagnitude.CriticalHitChance);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().CriticalHitDamageDef, EvaluateParameters, CapturedAttributesMagnitude.CriticalHitDamage);
	return CapturedAttributesMagnitude;
}

void UExecCalc_Damage::DetermineDebuff(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	const FGameplayEffectSpec& Spec, FAggregatorEvaluateParameters EvaluationParameters,
	const TMap<FGameplayTag, FGameplayEffectAttributeCaptureDefinition>& InTagsToDefs) const
{
	const FAuraGameplayTags& GameplayTags = FAuraGameplayTags::Get();

	for (TTuple<FGameplayTag, FGameplayTag> Pair : GameplayTags.DamageTypeToDebuff)
	{
		const FGameplayTag& DamageType = Pair.Key;
		const FGameplayTag& DebuffType = Pair.Value;

		const float DamageDoneByDamageType = Spec.GetSetByCallerMagnitude(DamageType, false, -10.f);
		//if damage done is a negative number it means that no damage was done by that damage type
		if (DamageDoneByDamageType > -1.f)
		{
			const float DebuffChance = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Chance, false, -1.f);

			const bool bIsDebuffApplied = FMath::RandRange(1, 100) < DebuffChance;
			if (bIsDebuffApplied)
			{
				//Apply Debuff by setting the variables in the effect context which will get handled in Aura Attribute Set
				FGameplayEffectContextHandle ContextHandle = Spec.GetContext();

				UAuraAbilitySystemLibrary::SetIsSuccessfulDebuff(ContextHandle, true);
				UAuraAbilitySystemLibrary::SetDamageType(ContextHandle,DamageType);

				const float DebuffDamage = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Damage, false, 0.f);
				const float DebuffDuration = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Duration, false, 0.f);
				const float DebuffFrequency = Spec.GetSetByCallerMagnitude(GameplayTags.Debuff_Frequency, false, 0.f);

				UAuraAbilitySystemLibrary::SetDebuffDamage(ContextHandle, DebuffDamage);
				UAuraAbilitySystemLibrary::SetDebuffDuration(ContextHandle, DebuffDuration);
				UAuraAbilitySystemLibrary::SetDebuffFrequency(ContextHandle, DebuffFrequency);
				
			}
		}
	}
}
