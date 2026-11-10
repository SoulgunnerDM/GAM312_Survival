#include "FPChara.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h" // Needed for the trace line
#include "ResourceNode.h"     // Needed to interact with resources

AFPChara::AFPChara()
{
    PrimaryActorTick.bCanEverTick = true;

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 50.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
}

void AFPChara::BeginPlay()
{
    Super::BeginPlay();

    // Call UpdateStats every 1.0 seconds, looping continuously
    GetWorldTimerManager().SetTimer(StatTimerHandle, this, &AFPChara::UpdateStats, 1.0f, true);
}

void AFPChara::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AFPChara::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // movement and camera bindings
    PlayerInputComponent->BindAxis("MoveForwardBack", this, &AFPChara::MoveForward);
    PlayerInputComponent->BindAxis("MoveLeftRight", this, &AFPChara::MoveRight);
    PlayerInputComponent->BindAxis("LookUpDown", this, &APawn::AddControllerPitchInput);
    PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);

    // jump bindings
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);

    // Bind the Interact Action (Mapped to 'E' in Project Settings)
    PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &AFPChara::Interact);
}

void AFPChara::MoveForward(float Value)
{
    if ((Controller != nullptr) && (Value != 0.0f))
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        AddMovementInput(Direction, Value * MoveSpeedMultiplier);
    }
}

void AFPChara::MoveRight(float Value)
{
    if ((Controller != nullptr) && (Value != 0.0f))
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
        AddMovementInput(Direction, Value * MoveSpeedMultiplier);
    }
}

void AFPChara::UpdateStats()
{
    // Hunger decreases over time
    Hunger -= 1.0f;

    // Damage over time when hunger reaches zero
    if (Hunger <= 0.0f)
    {
        Hunger = 0.0f;
        Health -= 2.0f;
    }

    // Stamina restores over time
    if (Stamina < 100.0f)
    {
        Stamina += 5.0f;
        if (Stamina > 100.0f) Stamina = 100.0f;
    }
}

void AFPChara::Interact()
{
    // Stamina decreases when performing tasks
    if (Stamina >= 10.0f)
    {
        Stamina -= 10.0f;

        // Trace collision that detects hit objects
        FVector StartLocation = FirstPersonCamera->GetComponentLocation();
        FVector ForwardVector = FirstPersonCamera->GetForwardVector();
        FVector EndLocation = StartLocation + (ForwardVector * 500.0f); // 500 units reach

        FHitResult HitResult;
        FCollisionQueryParams CollisionParams;
        CollisionParams.AddIgnoredActor(this); // Don't hit the player

        bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_Visibility, CollisionParams);

        // Draw a red line in the editor so I can see the trace working
        DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, false, 2.0f, 0, 1.0f);

        if (bHit)
        {
            AActor* HitActor = HitResult.GetActor();
            if (HitActor)
            {
                // Check if the actor I hit is a ResourceNode
                AResourceNode* HitResource = Cast<AResourceNode>(HitActor);
                if (HitResource)
                {
                    // Trigger the collection and pass 'this' (the player) so it gets the inventory
                    HitResource->CollectResource(this);
                }
            }
        }
    }
}