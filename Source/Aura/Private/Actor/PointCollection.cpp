// SipAndCode


#include "Actor/PointCollection.h"

#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "Kismet/KismetMathLibrary.h"

APointCollection::APointCollection()
{
	PrimaryActorTick.bCanEverTick = false;

	BasePoint = CreateDefaultSubobject<USceneComponent>("BasePoint");
	ImmutablePoints.Add(BasePoint);
	SetRootComponent(BasePoint);

	Pt_1 = CreateDefaultSubobject<USceneComponent>("Pt_1");
	ImmutablePoints.Add(Pt_1);
	Pt_1->SetupAttachment(BasePoint);

	Pt_2 = CreateDefaultSubobject<USceneComponent>("Pt_2");
	ImmutablePoints.Add(Pt_2);
	Pt_2->SetupAttachment(BasePoint);

	Pt_3 = CreateDefaultSubobject<USceneComponent>("Pt_3");
	ImmutablePoints.Add(Pt_3);
	Pt_3->SetupAttachment(BasePoint);

	Pt_4 = CreateDefaultSubobject<USceneComponent>("Pt_4");
	ImmutablePoints.Add(Pt_4);
	Pt_4->SetupAttachment(BasePoint);

	Pt_5 = CreateDefaultSubobject<USceneComponent>("Pt_5");
	ImmutablePoints.Add(Pt_5);
	Pt_5->SetupAttachment(BasePoint);

	Pt_6 = CreateDefaultSubobject<USceneComponent>("Pt_6");
	ImmutablePoints.Add(Pt_6);
	Pt_6->SetupAttachment(BasePoint);
}


TArray<USceneComponent*> APointCollection::GetPointsOnGround(const FVector& GroundLocation, int32 NumPoints,
                                                             float YawOverride)
{
	// checkf(NumPoints > ImmutablePoints.Num(), TEXT("Request points is out of bounds, increase Points in PointCollection cpp file"));
	TArray<USceneComponent*> result;

	for (USceneComponent* Pt : ImmutablePoints)
	{
		if (result.Num() >= NumPoints) return result;

		if ( Pt != BasePoint)
		{
			RotatePointAroundBase(YawOverride, Pt);
		}

		const FVector AdjustedLocation = TracePointToGround(Pt);
		Pt->SetWorldLocation(AdjustedLocation);
		result.Add(Pt);
	}
	return result;
}

void APointCollection::RotatePointAroundBase(float YawOverride, USceneComponent* Pt) const
{
	FVector ToBasePoint = Pt->GetComponentLocation() - BasePoint->GetComponentLocation();
	ToBasePoint = ToBasePoint.RotateAngleAxis(YawOverride, FVector::UpVector);
	Pt->SetWorldLocation(BasePoint->GetComponentLocation() + ToBasePoint);
}

FVector APointCollection::TracePointToGround(USceneComponent* Pt) const
{
	const FVector RaisedLocation = FVector(Pt->GetComponentLocation().X, Pt->GetComponentLocation().Y, Pt->GetComponentLocation().Z + 500.f);
	const FVector LoweredLocation = FVector(Pt->GetComponentLocation().X, Pt->GetComponentLocation().Y, Pt->GetComponentLocation().Z - 500.f);

	FHitResult HitResult;
	TArray<AActor*> ActorsToIgnore;
	UAuraAbilitySystemLibrary::GetLivePlayersWithinRadius(this, ActorsToIgnore, TArray<AActor*>(), 1500.f, GetActorLocation());

	FCollisionQueryParams LineTraceQueryParams;
	LineTraceQueryParams.AddIgnoredActors(ActorsToIgnore);
	GetWorld()->LineTraceSingleByProfile(HitResult, RaisedLocation, LoweredLocation, FName("BlockAll"), LineTraceQueryParams);

	return FVector(Pt->GetComponentLocation().X, Pt->GetComponentLocation().Y, HitResult.ImpactPoint.Z);
}

void APointCollection::BeginPlay()
{
	Super::BeginPlay();
}

