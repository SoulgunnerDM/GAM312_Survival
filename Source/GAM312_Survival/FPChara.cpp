#include "FPChara.h"
#include "Components/CapsuleComponent.h"

AFPChara::AFPChara()
{
    PrimaryActorTick.bCanEverTick = true;

    // Use first person perspective.
    // Start the camera and attach it to the character's collision capsule.
    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());

    // Elevate the camera to roughly eye-level (Z = 50 units up)
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 50.0f));

    // Manipulate camera using the mouse.
    // This tells the camera to follow the pawn's internal rotation controlled by the mouse.
    FirstPersonCamera->bUsePawnControlRotation = true;
}

void AFPChara::BeginPlay()
{
    Super::BeginPlay();
}

void AFPChara::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AFPChara::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // Updated to match your exact Project Settings axis names
    PlayerInputComponent->BindAxis("MoveForwardBack", this, &AFPChara::MoveForward);
    PlayerInputComponent->BindAxis("MoveLeftRight", this, &AFPChara::MoveRight);

    // Updated LookUp to LookUpDown
    PlayerInputComponent->BindAxis("LookUpDown", this, &APawn::AddControllerPitchInput);
    PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);

    // Bind the Jump action to Unreal's built-in Jump and StopJumping functions
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
}

void AFPChara::MoveForward(float Value)
{
    // Ensure we have a valid controller and input is actually being pressed
    if ((Controller != nullptr) && (Value != 0.0f))
    {
        // Calculate which way is currently "Forward" based on where the player is looking
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

        // Add movement in that direction, multiplied by our adjustable speed variable
        AddMovementInput(Direction, Value * MoveSpeedMultiplier);
    }
}

void AFPChara::MoveRight(float Value)
{
    if ((Controller != nullptr) && (Value != 0.0f))
    {
        // Calculate which way is currently "Right" based on where the player is looking
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        AddMovementInput(Direction, Value * MoveSpeedMultiplier);
    }
}