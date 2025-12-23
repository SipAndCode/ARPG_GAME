// SipAndCode


#include "AbilitySystem/Data/LevelUpInfo.h"

int32 ULevelUpInfo::FindLevelForXp(int32 TotalXP) const
{
	int32 Level = 1; 
	for (int i = 1; i < LevelUpInformation.Num(); i++)
	{
		if (TotalXP >= LevelUpInformation[i].LevelUpRequirement)
		{
			Level++;
		}
	}
	return Level; 
}

int32 ULevelUpInfo::GetAttributePointsForLevels(int32 FromLevel, int32 ToLevel)
{
	int32 AttributePoints = 0; 
	for (int i = FromLevel + 1; i < ToLevel + 1; i++)
	{
		AttributePoints += LevelUpInformation[i].AttributePointReward;
	}
	return AttributePoints;
}

int32 ULevelUpInfo::GetSpellPointsForLevels(int32 FromLevel, int32 ToLevel)
{
	int32 SpellPoints = 0;
	for (int i = FromLevel + 1; i < ToLevel + 1; i++)
	{
		SpellPoints += LevelUpInformation[i].SpellPointReward;
	}
	return SpellPoints;
}
