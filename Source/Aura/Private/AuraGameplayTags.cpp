// SipAndCode


#include "AuraGameplayTags.h"
#include "GameplayTagsManager.h"

//This is how to initialize a static variable in c++
FAuraGameplayTags FAuraGameplayTags::GameplayTags;


void FAuraGameplayTags::DefineAbilityTags()
{
	GameplayTags.Ability_None = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.None"),
		FString("Tag when we want no ability to be assigned, acts as NULL"));
	
	GameplayTags.Ability_Attack = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Attack"),
		FString("Tag given to basic attack abilities for enemies."));
	GameplayTags.Ability_Summon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Summon"),
		FString("Tag given to minion summoning abilities for enemies."));
	GameplayTags.Ability_Fire_FireBolt = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Fire.FireBolt"),
		FString("Tag given to the firebolt ability."));

	GameplayTags.Ability_Lightning_Electrocute = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Lightning.Electrocute"),
		FString("Tag given to the Electrocute ability."));

	GameplayTags.Ability_Arcane_ArcaneShards = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Arcane.ArcaneShards"),
		FString("Tag given to the Arcane Shards Ability."));

	GameplayTags.Ability_Passive_LifeSiphon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Passive.LifeSiphon"),
		FString("Tag given to the passive Life Siphon ability."));

	GameplayTags.Ability_Passive_ManaSiphon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Passive.ManaSiphon"),
		FString("Tag given to the passive Mana Siphon ability."));

	GameplayTags.Ability_Passive_HaloOfProtection = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Passive.HaloOfProtection"),
		FString("Tag given to the passive Halo of Protection ability."));

	GameplayTags.Ability_HitReact = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.HitReact"),
		FString("Tag given to the hit react ability."));

	GameplayTags.Ability_Status_Locked = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Status.Locked"),
		FString("Tag given to an ability that is locked due to requirements."));

	GameplayTags.Ability_Status_Eligible = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Status.Eligible"),
		FString("Tag given to an ability that is eligible to be unlocked and player can put points into."));

	GameplayTags.Ability_Status_Unlocked = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Status.Unlocked"),
		FString("Tag given to an ability that is unlocked and player has put at least on point into it."));

	GameplayTags.Ability_Status_Equipped = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Status.Equipped"),
		FString("Tag given to an ability that is equipped by the player (put onto hotbar)."));

	GameplayTags.Ability_Type_None = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Type.None"),
		FString("Tag given to abilities such as death and hit react(not spells)."));

	GameplayTags.Ability_Type_Offensive = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Type.Offensive"),
		FString("Tag given to offensive abilities such as fireball"));

	GameplayTags.Ability_Type_Passive = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Ability.Type.Passive"),
		FString("Tag given to passive abilities"));
}

void FAuraGameplayTags::DefineDamageTags()
{
	GameplayTags.Damage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage"),
		FString("Tag for damage so that each ability can have it's own damage base."));

	GameplayTags.Damage_Fire = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage.Fire"),
		FString("Tag for abilities that do fire damage. This affects damage calculation"
			"in ExecCalc."));
	GameplayTags.Damage_Lightning = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage.Lightning"),
		FString("Tag for abilities that do lightning damage. This affects damage calculation"
			"in ExecCalc."));
	GameplayTags.Damage_Arcane = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage.Arcane"),
		FString("Tag for abilities that do arcane damage. This affects damage calculation"
			"in ExecCalc."));
	GameplayTags.Damage_Physical = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage.Physical"),
		FString("Tag for abilities that do physical damage. This affects damage calculation"
			"in ExecCalc."));
}

void FAuraGameplayTags::DefineResistanceTags()
{
	GameplayTags.Attribute_Resistance_Arcane = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Resistance.Arcane"),
		FString("Attribute that represents damage reduction against arcane damage. "
			"This affects damage calculation in ExecCalc."));
	GameplayTags.Attribute_Resistance_Fire = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Resistance.Fire"),
		FString("Attribute that represents damage reduction against fire damage. "
			"This affects damage calculation in ExecCalc."));
	GameplayTags.Attribute_Resistance_Lightning = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Resistance.Lightning"),
		FString("Attribute that represents damage reduction against lightning damage. "
			"This affects damage calculation in ExecCalc."));
	GameplayTags.Attribute_Resistance_Physical = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Resistance.Physical"),
		FString("Attribute that represents damage reduction against physical damage. "
			"This affects damage calculation in ExecCalc."));
}

void FAuraGameplayTags::InitializeNativeGameplayTags()
{
	DefineInputTags();
	DefinePrimaryAttributes();
	DefineSecondaryAttributes();
	DefineUIMessageTags();
	DefineDamageTags();
	DefineResistanceTags();

	/* DEBUFFS */

	GameplayTags.Debuff_Arcane = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Arcane"),
		FString("Tag that represents arcane debuff upon using arcane spells. "
		  "This affects damage calculation in ExecCalc."));
	GameplayTags.Debuff_Burn = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Burn"),
		FString("Tag that represents burn debuff upon using fire spells. "
		  "This affects damage calculation in ExecCalc."));
	GameplayTags.Debuff_Bleed = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Bleed"),
		FString("Tag that represents bleed debuff upon using physical abilities. "
		  "This affects damage calculation in ExecCalc."));
	GameplayTags.Debuff_Stun = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Stun"),
		FString("Tag that represents stun debuff upon using lightning spells. "
		  "This affects damage calculation in ExecCalc."));

	GameplayTags.DamageTypeToDebuff.Add(GameplayTags.Damage_Arcane, GameplayTags.Debuff_Arcane);
	GameplayTags.DamageTypeToDebuff.Add(GameplayTags.Damage_Fire, GameplayTags.Debuff_Burn);
	GameplayTags.DamageTypeToDebuff.Add(GameplayTags.Damage_Lightning, GameplayTags.Debuff_Stun);
	GameplayTags.DamageTypeToDebuff.Add(GameplayTags.Damage_Physical, GameplayTags.Debuff_Bleed);

	GameplayTags.Debuff_Chance = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Chance"),
		FString("Tag that represents debuff chance. "
		  "This affects damage calculation in ExecCalc."));
	GameplayTags.Debuff_Frequency = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Frequency"),
		FString("Tag that represents how often debuff damage ticks. "
		  "This affects damage calculation in ExecCalc."));
	GameplayTags.Debuff_Damage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Damage"),
		FString("Tag that represents debuff damage. "
		  "This affects damage calculation in ExecCalc."));
	GameplayTags.Debuff_Duration = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Duration"),
		FString("Tag that represents debuff duration. "
		  "This affects damage calculation in ExecCalc."));
	
	/* Meta Attributes */
	GameplayTags.Attribute_Meta_IncomingXP = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Meta.IncomingXP"),
		FString("Meta attribute for incoming xp from killing a mob."));
	
	
	GameplayTags.DamageTypeToDamageResistanceMap.Add(GameplayTags.Damage_Fire, GameplayTags.Attribute_Resistance_Fire);
	GameplayTags.DamageTypeToDamageResistanceMap.Add(GameplayTags.Damage_Lightning, GameplayTags.Attribute_Resistance_Lightning);
	GameplayTags.DamageTypeToDamageResistanceMap.Add(GameplayTags.Damage_Arcane, GameplayTags.Attribute_Resistance_Arcane);
	GameplayTags.DamageTypeToDamageResistanceMap.Add(GameplayTags.Damage_Physical, GameplayTags.Attribute_Resistance_Physical);
	
	GameplayTags.Effects_HitReact = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effects.HitReact"),
		FString("Tag given to enemies when hit."));

	/* Abilities */
	DefineAbilityTags();

	/* Cooldowns */
	
	GameplayTags.Cooldown_Fire_FireBolt = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.Fire.FireBolt"),
		FString("Tag given to the firebolt ability cooldown."));

	/* Montage Combat Socket Tags*/
	GameplayTags.CombatSocket_Weapon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("CombatSocket.Weapon"),
		FString("Tag given to basic attacks with weapon montages. These are used to get appropriate sockets for doing damage."));
	GameplayTags.CombatSocket_LeftHand = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("CombatSocket.LeftHand"),
		FString("Tag given to basic attack montages that use left hand.These are used to get appropriate sockets for doing damage."));
	GameplayTags.CombatSocket_RightHand = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("CombatSocket.RightHand"),
		FString("Tag given to basic attack montages that use right hand.These are used to get appropriate sockets for doing damage."));
	GameplayTags.CombatSocket_Tail = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("CombatSocket.Tail"),
		FString("Tag given to basic attack montages that use the tail.These are used to get appropriate sockets for doing damage."));

	/* Attack Montage Tags */

	GameplayTags.Montage_Attack_1 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Montage.Attack.1"),
		FString("A gameplay tag associated to attacks, this is used mainly to identify the montages."));
	GameplayTags.Montage_Attack_2 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Montage.Attack.2"),
		FString("A gameplay tag associated to attacks, this is used mainly to identify the montages."));
	GameplayTags.Montage_Attack_3 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Montage.Attack.3"),
		FString("A gameplay tag associated to attacks, this is used mainly to identify the montages."));

	/* Player Tags */
	GameplayTags.Player_Block_CursorTrace = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Player.Block.CursorTrace"),
		FString("A gameplay tag given to the player when we don't want to allow cursor traces. Example"
		  "when we are channeling an ability."));
	GameplayTags.Player_Block_InputHeld = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Player.Block.InputHeld"),
		FString("A gameplay tag given to the player when we don't want to allow input held operations. Example"
		  "when we are channeling an ability."));
	GameplayTags.Player_Block_InputPressed = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Player.Block.InputPressed"),
		FString("A gameplay tag given to the player when we don't want to allow input press operations. Example"
		  "when we are channeling an ability."));
	GameplayTags.Player_Block_InputReleased = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Player.Block.InputReleased"),
		FString("A gameplay tag given to the player when we don't want to allow input released operations. Example"
		  "when we are channeling an ability."));
}

void FAuraGameplayTags::DefineInputTags()
{
	GameplayTags.InputTag_PrimaryAction = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.PrimaryAction"),
		FString("Input Tag for primary action."));
	GameplayTags.InputTag_SecondaryAction = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.SecondaryAction"),
		FString("Input Tag for secondary action."));
	GameplayTags.InputTag_ActionSlot1 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.ActionSlot1"),
		FString("Input Tag for first action slot."));
	GameplayTags.InputTag_ActionSlot2 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.ActionSlot2"),
		FString("Input Tag for second action slot."));
	GameplayTags.InputTag_ActionSlot3 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.ActionSlot3"),
		FString("Input Tag for third action slot."));
	GameplayTags.InputTag_ActionSlot4 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.ActionSlot4"),
		FString("Input Tag for fourth action slot."));
	
	GameplayTags.InputTag_Passive_1 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.Passive.1"),
		FString("Input Tag for first passive slot."));
	GameplayTags.InputTag_Passive_2 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.Passive.2"),
		FString("Input Tag for second passive slot."));
}

void FAuraGameplayTags::DefinePrimaryAttributes()
{
	GameplayTags.Attribute_Primary_Strength = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Primary.Strength"),
		FString("Increases physical damage."));
	GameplayTags.Attribute_Primary_Intelligence = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Primary.Intelligence"),
		FString("Increases magical damage."));
	GameplayTags.Attribute_Primary_Resilience = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Primary.Resilience"),
		FString("Increases armor and armor penetration."));
	GameplayTags.Attribute_Primary_Vigor = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Primary.Vigor"),
		FString("Increases health."));
}

void FAuraGameplayTags::DefineSecondaryAttributes()
{
	GameplayTags.Attribute_Secondary_Armor = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.Armor"),
		FString("Reduces damage taken and increases chance to block."));
	GameplayTags.Attribute_Secondary_ArmorPenetration = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.ArmorPenetration"),
		FString("Ignores Percentage of enemy armor, increases critical hit chance."));
	GameplayTags.Attribute_Secondary_BlockChance = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.BlockChance"),
		FString("Chance to cut incoming damage in half."));
	GameplayTags.Attribute_Secondary_CriticalHitChance = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.CriticalHitChance"),
		FString("Chance to double damage plus critical hit bonus."));
	GameplayTags.Attribute_Secondary_CriticalHitDamage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.CriticalHitDamage"),
		FString("Bonus damage added when a critical his is scored."));
	GameplayTags.Attribute_Secondary_CriticalHitResistance = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.CriticalHitResistance"),
		FString("Reduces Critical Hit Chance of attacking enemies."));
	GameplayTags.Attribute_Secondary_HealthRegeneration = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.HealthRegeneration"),
		FString("Amount of health regenerated every 1 second."));
	GameplayTags.Attribute_Secondary_ManaRegeneration = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.ManaRegeneration"),
		FString("Amount of mana regenerated every 1 second."));
	GameplayTags.Attribute_Secondary_MaxHealth = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.MaxHealth"),
		FString("Maximum amount of health obtainable."));
	GameplayTags.Attribute_Secondary_MaxMana = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.MaxMana"),
		FString("Maximum amount of mana obtainable."));
}

void FAuraGameplayTags::DefineUIMessageTags()
{
	GameplayTags.UIMessage_Potion_Health = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("UIMessage.Potions.Health"),
		FString("Input tag for health potions."));
	GameplayTags.UIMessage_Potion_Mana = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("UIMessage.Potions.Mana"),
		FString("Input tag for mana potions."));
	GameplayTags.UIMessage_Potion_Rejuv = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("UIMessage.Potions.Rejuv"),
		FString("Input tag for Rejuvenation potions."));
}