#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ResourceNode.generated.h"

// Define the types of resources I can collect (Tree, Rock, Bush)
UENUM(BlueprintType)
enum class EResourceType : uint8
{
    Wood UMETA(DisplayName = "Wood (Tree)"),
    Stone UMETA(DisplayName = "Stone (Rock)"),
    Berry UMETA(DisplayName = "Berry (Bush)")
};

UCLASS()
class GAM312_SURVIVAL_API AResourceNode : public AActor
{
    GENERATED_BODY()

public:
    AResourceNode();

protected:
    virtual void BeginPlay() override;

public:
    // The physical mesh in the world so I have something to look at and trace against
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UStaticMeshComponent* MeshComponent;

    // Dropdown in the editor to select what kind of resource this specific node gives
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource Properties")
    EResourceType NodeType;

    // Must collect and deplete when empty
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource Properties")
    int32 ResourceAmount = 5;

    // Function called by the player when they hit this with a trace
    void CollectResource(class AFPChara* InteractingPlayer);
};