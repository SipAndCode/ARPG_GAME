// SipAndCode


#include "AbilitySystem/Abilities/AuraSummonAbility.h"

#include "Kismet/KismetSystemLibrary.h"

TArray<FVector> UAuraSummonAbility::CalculateSpawnLocations()
{
	TArray<FVector> SpawnLocations;
	
	const FVector SummonerForwardVector = GetAvatarActorFromActorInfo()->GetActorForwardVector();
	const FVector SummonerLocation = GetAvatarActorFromActorInfo()->GetActorLocation();
	const FVector LeftSpreadBoundary = SummonerForwardVector.RotateAngleAxis(-SpawnSpreadAngle / 2, FVector::UpVector);

	const float DeltaVector = SpawnSpreadAngle / NumberOfMinionsToSpawn;

	for(int i = 0; i < NumberOfMinionsToSpawn; i++)
	{
		FVector SpawnDirection = LeftSpreadBoundary.RotateAngleAxis(i*DeltaVector, FVector::UpVector);
		FVector SpawnLocation = SummonerLocation + (SpawnDirection * FMath::FRandRange(MinSpawnDistance, MaxSpawnDistance));

		/* Make sure that the minions are spawned on the floor*/
		FHitResult GroundHitResult;
		GetWorld()->LineTraceSingleByChannel(GroundHitResult, SpawnLocation + FVector(0.f, 0.f, 400.f),
			SpawnLocation - FVector(0.f,0.f,400.f), ECC_Visibility );
		if (GroundHitResult.bBlockingHit)
		{
			SpawnLocation = GroundHitResult.ImpactPoint;
		}
		SpawnLocations.Add(SpawnLocation);
		
		// DrawDebugSphere(GetWorld(), SpawnLocation, 18.f, 12, FColor::Cyan, false, 3.f );
		// UKismetSystemLibrary::DrawDebugArrow(GetAvatarActorFromActorInfo(), SummonerLocation, SummonerLocation + SpawnDirection * MaxSpawnDistance, 4.f, FLinearColor::Green, 3.f );
		// DrawDebugSphere(GetWorld(), SummonerLocation + SpawnDirection * MinSpawnDistance, 5.f, 12, FColor::Red, false, 3.f );
		// DrawDebugSphere(GetWorld(), SummonerLocation + SpawnDirection * MaxSpawnDistance, 5.f, 12, FColor::Red, false, 3.f );
	}

	return SpawnLocations;
}

TSubclassOf<APawn> UAuraSummonAbility::GetRandomMinionClass()
{
	const int32 RandomIndex = FMath::RandRange(0, MinionClasses.Num()-1);
	return MinionClasses[RandomIndex];
}
