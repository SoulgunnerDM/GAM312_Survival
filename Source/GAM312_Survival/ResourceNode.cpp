#include "ResourceNode.h"
#include "Engine/Engine.h"
#include "FPChara.h" // Include player so we can add to their inventory

AResourceNode::AResourceNode()
{
    // Resource nodes don't need to tick every frame
    PrimaryActorTick.bCanEverTick = false;

    // Create the visual mesh component and make it the root of the actor
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;
}

void AResourceNode::BeginPlay()
{
    Super::BeginPlay();
}

void AResourceNode::CollectResource(AFPChara* InteractingPlayer)
{
    // Collect and deplete when empty
    if (ResourceAmount > 0 && InteractingPlayer != nullptr)
    {
        ResourceAmount--; // Deplete node by 1

        // Add to the correct player inventory slot based on the node type
        switch (NodeType)
        {
        case EResourceType::Wood:
            InteractingPlayer->Wood++;
            break;
        case EResourceType::Stone:
            InteractingPlayer->Stone++;
            break;
        case EResourceType::Berry:
            InteractingPlayer->Berry++;
            break;
        }
        if (GEngine)
        {
            // Format a string to show the node depleting and the player's current total inventory
            FString Message = FString::Printf(TEXT("Node remaining: %d | Total Wood: %d, Stone: %d, Berry: %d"),
                ResourceAmount, InteractingPlayer->Wood, InteractingPlayer->Stone, InteractingPlayer->Berry);

            // Print it to the top left of the screen in green for 3 seconds
            GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, Message);
        }

        // If the node is empty, destroy it to remove it from the world
        if (ResourceAmount <= 0)
        {
            Destroy();
        }
    }
}