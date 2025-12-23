// SipAndCode


#include "AbilitySystem/Data/AttributeInfo.h"

#include "Aura/AuraLogChannels.h"

FAuraAttributeInfo UAttributeInfo::GetAttributeInfoByGameTag(const FGameplayTag& GameplayTag, bool bLogNotFound) const
{
	for(auto AttributeInfo : AttributeInformation)
	{
		if (AttributeInfo.AttributeTag.MatchesTagExact(GameplayTag))
		{
			return AttributeInfo;
		}
	}

	if (bLogNotFound)
	{
		UE_LOG(LogAura, Error, TEXT("Can't find Info for AttributeTag [%s] on AttributeInfo [%s]."), *GameplayTag.ToString(),*GetNameSafe(this));
	}

	return FAuraAttributeInfo();
}
