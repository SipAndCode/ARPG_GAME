// SipAndCode

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

/**
 * This is a singleton responsible for handling gameplay tags. This includes initializing them and retrieving them.
 */
struct FAuraGameplayTags
{
public:
 static const FAuraGameplayTags& Get() {return GameplayTags;}
 static void DefineAbilityTags();
 static void DefineDamageTags();
 static void DefineResistanceTags();
 static void InitializeNativeGameplayTags();

 FGameplayTag Attribute_Primary_Strength;
 FGameplayTag Attribute_Primary_Intelligence;
 FGameplayTag Attribute_Primary_Resilience;
 FGameplayTag Attribute_Primary_Vigor;
 
 FGameplayTag Attribute_Secondary_Armor;
 FGameplayTag Attribute_Secondary_ArmorPenetration;
 FGameplayTag Attribute_Secondary_BlockChance;
 FGameplayTag Attribute_Secondary_CriticalHitChance;
 FGameplayTag Attribute_Secondary_CriticalHitDamage;
 FGameplayTag Attribute_Secondary_CriticalHitResistance;
 FGameplayTag Attribute_Secondary_HealthRegeneration;
 FGameplayTag Attribute_Secondary_ManaRegeneration;
 FGameplayTag Attribute_Secondary_MaxHealth;
 FGameplayTag Attribute_Secondary_MaxMana;

 FGameplayTag Attribute_Resistance_Fire;
 FGameplayTag Attribute_Resistance_Lightning;
 FGameplayTag Attribute_Resistance_Arcane;
 FGameplayTag Attribute_Resistance_Physical;

 FGameplayTag Debuff_Burn;
 FGameplayTag Debuff_Stun;
 FGameplayTag Debuff_Arcane;
 FGameplayTag Debuff_Bleed;

 FGameplayTag Debuff_Chance;
 FGameplayTag Debuff_Damage;
 FGameplayTag Debuff_Duration;
 FGameplayTag Debuff_Frequency; 
 
 FGameplayTag Attribute_Meta_IncomingXP;
 
 FGameplayTag InputTag_PrimaryAction;
 FGameplayTag InputTag_SecondaryAction;
 FGameplayTag InputTag_ActionSlot1;
 FGameplayTag InputTag_ActionSlot2;
 FGameplayTag InputTag_ActionSlot3;
 FGameplayTag InputTag_ActionSlot4;
 FGameplayTag InputTag_Passive_1;
 FGameplayTag InputTag_Passive_2;
 
 FGameplayTag Damage;
 FGameplayTag Damage_Fire;
 FGameplayTag Damage_Physical;
 FGameplayTag Damage_Arcane;
 FGameplayTag Damage_Lightning;

 FGameplayTag Ability_None;
 FGameplayTag Ability_Attack;
 FGameplayTag Ability_Summon;
 
 FGameplayTag Ability_Fire_FireBolt;
 FGameplayTag Ability_Lightning_Electrocute;
 FGameplayTag Ability_Arcane_ArcaneShards;

 FGameplayTag Ability_Passive_HaloOfProtection;
 FGameplayTag Ability_Passive_LifeSiphon;
 FGameplayTag Ability_Passive_ManaSiphon;

 FGameplayTag Ability_HitReact;

 FGameplayTag Ability_Status_Locked;
 FGameplayTag Ability_Status_Eligible;
 FGameplayTag Ability_Status_Unlocked;
 FGameplayTag Ability_Status_Equipped;

 FGameplayTag Ability_Type_Offensive;
 FGameplayTag Ability_Type_Passive;
 FGameplayTag Ability_Type_None;

 FGameplayTag Cooldown_Fire_FireBolt;

 FGameplayTag CombatSocket_Weapon;
 FGameplayTag CombatSocket_LeftHand;
 FGameplayTag CombatSocket_RightHand;
 FGameplayTag CombatSocket_Tail;
 
 TMap<FGameplayTag, FGameplayTag> DamageTypeToDamageResistanceMap;
 TMap<FGameplayTag, FGameplayTag> DamageTypeToDebuff;
 
 FGameplayTag Effects_HitReact;

 FGameplayTag UIMessage_Potion_Health;
 FGameplayTag UIMessage_Potion_Mana;
 FGameplayTag UIMessage_Potion_Rejuv;

 /* Ability Montages */
 FGameplayTag Montage_Attack_1;
 FGameplayTag Montage_Attack_2;
 FGameplayTag Montage_Attack_3;
 FGameplayTag Montage_Attack_4;

 /* Player Tags for Controller and other things */
 FGameplayTag Player_Block_InputPressed;
 FGameplayTag Player_Block_InputHeld;
 FGameplayTag Player_Block_InputReleased;
 FGameplayTag Player_Block_CursorTrace;
 
private:
 //check cpp file to see how to initialize this
 static FAuraGameplayTags GameplayTags;
 static void DefineUIMessageTags();
 static void DefineInputTags();
 static void DefinePrimaryAttributes();
 static void DefineSecondaryAttributes();
};
