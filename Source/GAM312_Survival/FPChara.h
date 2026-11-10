#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Camera/CameraComponent.h" // Required for the First Person Camera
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

    // RUBRIC REQUIREMENT 1.3: Stamina (float), Decrease when performing tasks, restores over time
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Stats")
    float Stamina = 100.0f;

    // Resource Inventory (ints)
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Inventory")
    int32 Wood = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Inventory")
    int32 Stone = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Inventory")
    int32 Berry = 0;
};