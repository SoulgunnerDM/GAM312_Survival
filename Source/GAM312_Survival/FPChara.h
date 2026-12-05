#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Camera/CameraComponent.h" // Required for the First Person Camera
#include "BuildingPart.h"           // Required for placeable shelter objects
#include "Blueprint/UserWidget.h"   // Required for the Player Stat HUD widget
#include "FPChara.generated.h"      // MUST be the final include

UCLASS()
class GAM312_SURVIVAL_API AFPChara : public ACharacter
{
    GENERATED_BODY()

public:
    AFPChara();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    // Adjust speed. 
    // EditAnywhere allows this variable to be changed directly in the Unreal Editor.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float MoveSpeedMultiplier = 1.0f;

protected:
    // First person perspective.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    UCameraComponent* FirstPersonCamera;

    // Movement functions to be bound to WASD
    void MoveForward(float Value);
    void MoveRight(float Value);

    // Interaction function bound to the 'E' key
    void Interact();

    // Timer function to handle Hunger, Health, and Stamina over time
    void UpdateStats();
    FTimerHandle StatTimerHandle;

public:
    // Health (float), Damage over time when hunger reaches zero
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Stats")
    float Health = 100.0f;

    // Hunger (float), Decrease over time
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Stats")
    float Hunger = 100.0f;

    // Stamina (float), Decrease when performing tasks, restores over time
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Stats")
    float Stamina = 100.0f;

    // Resource Inventory (ints)
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Inventory")
    int32 Wood = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Inventory")
    int32 Stone = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Inventory")
    int32 Berry = 0;

    // Blueprint classes to spawn when selected in the HUD (Assigned in BP_FPChara Details)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
    TSubclassOf<ABuildingPart> WallClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
    TSubclassOf<ABuildingPart> FloorClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
    TSubclassOf<ABuildingPart> CeilingClass;

    // Tracks the active ghost/preview shelter piece moving along the player's trace
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Building")
    ABuildingPart* CurrentPreviewPart = nullptr;

    // Tracks whether the building HUD widget is currently open
    UPROPERTY(BlueprintReadWrite, Category = "Building")
    bool bIsBuildMenuOpen = false;

    // Spawns the selected shelter part if resource requirements are met (Called by UI buttons)
    UFUNCTION(BlueprintCallable, Category = "Building")
    void SelectBuildingPart(EBuildingType PartType);

    // Locks the preview piece into the world, enables collision, and deducts inventory
    UFUNCTION(BlueprintCallable, Category = "Building")
    void PlaceBuildingPart();

    // Toggles the building HUD open and closed (Bound to keypress)
    void ToggleBuildMenu();

    // Blueprint event implemented in BP_FPChara to add/remove the UMG Widget from viewport
    UFUNCTION(BlueprintImplementableEvent, Category = "Building")
    void OnToggleBuildMenu(bool bOpen);

    // Blueprint Widget class for the persistent player stats HUD (Assigned in BP_FPChara Details)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player HUD")
    TSubclassOf<class UUserWidget> PlayerHUDClass;

    // Reference to the active HUD widget instance on screen
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player HUD")
    class UUserWidget* PlayerHUDWidget = nullptr;

    // ==================== STEPPING STONE SIX: GAME LOOP ====================

    /** Total time allotted in seconds to complete all survival objectives */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Loop")
    float TimeRemaining = 120.0f;

    /** Number of objectives the player has currently completed (e.g., resources gathered or parts built) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Loop")
    int32 ObjectivesCompleted = 0;

    /** Total number of objectives required to trigger the Win condition */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Loop")
    int32 TotalObjectivesRequired = 3;

    /** Tracks whether the match has already ended so Win/Lose triggers only once */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Loop")
    bool bGameOver = false;

    /** Widget class assigned in Blueprint for the Win screen */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<UUserWidget> WinWidgetClass;

    /** Widget class assigned in Blueprint for the Lose screen */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<UUserWidget> LoseWidgetClass;

    /** Increments objective progress and checks if the player has won within the time limit */
    UFUNCTION(BlueprintCallable, Category = "Game Loop")
    void CompleteObjective();

    /** Displays the Win or Lose widget, unlocks the mouse cursor, and pauses gameplay */
    UFUNCTION(BlueprintCallable, Category = "Game Loop")
    void TriggerEndGame(bool bPlayerWon);

};