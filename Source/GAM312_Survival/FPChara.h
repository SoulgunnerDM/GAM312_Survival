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
};