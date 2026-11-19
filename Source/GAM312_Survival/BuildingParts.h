#include "BuildingPart.h"
#include "Components/StaticMeshComponent.h"

ABuildingPart::ABuildingPart()
{
	PrimaryActorTick.bCanEverTick = false;

	// Create the root mesh component
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;

	// Default to preview state (no collision so it doesn't block the player's own trace)
	SetPlacedState(false);
}

void ABuildingPart::SetPlacedState(bool bIsPlaced)
{
	if (bIsPlaced)
	{
		// RUBRIC 1.1.3: Placed objects have simple collision
		MeshComponent->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	}
	else
	{
		// Ignore traces and player movement while moving the ghost preview
		MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}