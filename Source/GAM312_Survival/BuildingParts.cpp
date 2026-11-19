#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BuildingPart.generated.h"

UENUM(BlueprintType)
enum class EBuildingType : uint8
{
	Wall UMETA(DisplayName = "Wall"),
	Floor UMETA(DisplayName = "Floor"),
	Ceiling UMETA(DisplayName = "Ceiling")
};

UCLASS()
class GAM312_SURVIVAL_API ABuildingPart : public AActor
{
	GENERATED_BODY()

public:
	ABuildingPart();

	// Visual mesh for the wall, floor, or ceiling
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* MeshComponent;

	// Identifies what piece this is
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building Properties")
	EBuildingType PartType;

	// Toggles collision off while previewing, and on once placed
	void SetPlacedState(bool bIsPlaced);
};
