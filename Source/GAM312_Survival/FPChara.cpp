#include "FPChara.h"
#include "Blueprint/UserWidget.h" // Required for creating and displaying the Player Stat HUD widget
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h" // Needed for the trace line
#include "ResourceNode.h"     // Needed to interact with resources
#include "BuildingPart.h"     // Needed for placeable shelter objects
#include "Engine/Engine.h"    // Needed for on-screen debug messages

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

    // Create and add the persistent Player Stat HUD widget to the viewport on startup
    if (PlayerHUDClass != nullptr)
    {
        PlayerHUDWidget = CreateWidget<UUserWidget>(GetWorld(), PlayerHUDClass);
        if (PlayerHUDWidget != nullptr)
        {
            PlayerHUDWidget->AddToViewport();
        }
    }
}

void AFPChara::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Stop processing game-loop timers and building previews once the player has won or lost
    if (bGameOver)
    {
        return;
    }

    // Lose Condition 1: Player health reaches 0
    if (Health <= 0.0f)
    {
        TriggerEndGame(false);
        return;
    }

    // Decrement the allotted countdown timer each frame
    TimeRemaining -= DeltaTime;

    // Lose Condition 2: Time runs out before all objectives are completed
    if (TimeRemaining <= 0.0f)
    {
        TimeRemaining = 0.0f;
        TriggerEndGame(false);
        return;
    }

    // Move the active building preview object via line trace collision
    if (CurrentPreviewPart != nullptr)
    {
        FVector StartLocation = FirstPersonCamera->GetComponentLocation();
        FVector ForwardVector = FirstPersonCamera->GetForwardVector();
        FVector EndLocation = StartLocation + (ForwardVector * 600.0f); // 600 units building reach

        FHitResult HitResult;
        FCollisionQueryParams CollisionParams;
        CollisionParams.AddIgnoredActor(this);
        CollisionParams.AddIgnoredActor(CurrentPreviewPart);

        bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_Visibility, CollisionParams);

        // Snap the preview piece to the trace hit point, or float at max reach if aiming at the sky
        FVector TargetLocation = bHit ? HitResult.Location : EndLocation;
        CurrentPreviewPart->SetActorLocation(TargetLocation);

        // Rotate the piece to match the player's horizontal camera direction
        FRotator NewRotation = FRotator(0.0f, GetControlRotation().Yaw, 0.0f);
        CurrentPreviewPart->SetActorRotation(NewRotation);
    }
}

void AFPChara::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // Movement and camera bindings
    PlayerInputComponent->BindAxis("MoveForwardBack", this, &AFPChara::MoveForward);
    PlayerInputComponent->BindAxis("MoveLeftRight", this, &AFPChara::MoveRight);
    PlayerInputComponent->BindAxis("LookUpDown", this, &APawn::AddControllerPitchInput);
    PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);

    // Jump bindings
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);

    // Bind the Interact Action (Mapped to 'E' in Project Settings)
    PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &AFPChara::Interact);

    // Bind Building System Actions (Mapped to 'B' and 'Left Mouse Button' in Project Settings)
    PlayerInputComponent->BindAction("ToggleBuildMenu", IE_Pressed, this, &AFPChara::ToggleBuildMenu);
    PlayerInputComponent->BindAction("PlaceBuilding", IE_Pressed, this, &AFPChara::PlaceBuildingPart);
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
        FVector EndLocation = StartLocation + (ForwardVector * 200.0f); // 200 units reach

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

void AFPChara::ToggleBuildMenu()
{
    // Flip the menu state and notify Blueprints to add/remove the UMG widget
    bIsBuildMenuOpen = !bIsBuildMenuOpen;
    OnToggleBuildMenu(bIsBuildMenuOpen);
}

void AFPChara::SelectBuildingPart(EBuildingType PartType)
{
    // Clean up any existing unplaced preview object before spawning a new one
    if (CurrentPreviewPart != nullptr)
    {
        CurrentPreviewPart->Destroy();
        CurrentPreviewPart = nullptr;
    }

    TSubclassOf<ABuildingPart> ClassToSpawn = nullptr;

    // Check required resources for each craftable shelter item
    if (PartType == EBuildingType::Wall && Wood >= 2)
    {
        ClassToSpawn = WallClass;
    }
    else if (PartType == EBuildingType::Floor && Wood >= 2 && Stone >= 1)
    {
        ClassToSpawn = FloorClass;
    }
    else if (PartType == EBuildingType::Ceiling && Wood >= 1 && Stone >= 2)
    {
        ClassToSpawn = CeilingClass;
    }

    // Spawn the selected object in the level if the player can afford it
    if (ClassToSpawn != nullptr)
    {
        FVector SpawnLoc = FirstPersonCamera->GetComponentLocation() + (FirstPersonCamera->GetForwardVector() * 300.0f);
        CurrentPreviewPart = GetWorld()->SpawnActor<ABuildingPart>(ClassToSpawn, SpawnLoc, FRotator::ZeroRotator);

        // Automatically close the HUD so the player can aim and place the piece
        if (bIsBuildMenuOpen)
        {
            ToggleBuildMenu();
        }
    }
    else if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Not enough resources to craft this piece!"));
    }
}

void AFPChara::PlaceBuildingPart()
{
    // Only execute if the player is currently holding a preview piece
    if (CurrentPreviewPart != nullptr)
    {
        // Deduct the required resources from the player's inventory upon placement
        switch (CurrentPreviewPart->PartType)
        {
        case EBuildingType::Wall:
            Wood -= 2;
            break;
        case EBuildingType::Floor:
            Wood -= 2;
            Stone -= 1;
            break;
        case EBuildingType::Ceiling:
            Wood -= 1;
            Stone -= 2;
            break;
        }

        // Enable simple collision on the placed object and release it into the world
        CurrentPreviewPart->SetPlacedState(true);
        CurrentPreviewPart = nullptr;

        // Count each placed shelter piece toward the player's win objectives
        CompleteObjective();

        if (GEngine)
        {
            FString Msg = FString::Printf(TEXT("Placed! Objectives: %d/%d | Remaining - Wood: %d | Stone: %d"),
                ObjectivesCompleted, TotalObjectivesRequired, Wood, Stone);
            GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Cyan, Msg);
        }
    }
}

void AFPChara::CompleteObjective()
{
    // Prevent late objective completions after the game loop has ended
    if (bGameOver)
    {
        return;
    }

    ObjectivesCompleted++;

    // Win Condition: All required objectives completed while time still remains
    if (ObjectivesCompleted >= TotalObjectivesRequired && TimeRemaining > 0.0f)
    {
        TriggerEndGame(true);
    }
}

void AFPChara::TriggerEndGame(bool bPlayerWon)
{
    bGameOver = true;

    // Select the appropriate widget class based on win or lose outcome
    TSubclassOf<UUserWidget> SelectedWidgetClass = bPlayerWon ? WinWidgetClass : LoseWidgetClass;

    if (SelectedWidgetClass)
    {
        UUserWidget* EndWidget = CreateWidget<UUserWidget>(GetWorld(), SelectedWidgetClass);
        if (EndWidget)
        {
            EndWidget->AddToViewport(10);
        }
    }

    // Switch input mode to UI Only and show cursor so the player can click Restart or Quit
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        FInputModeUIOnly InputMode;
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        PC->SetInputMode(InputMode);
        PC->bShowMouseCursor = true;
        PC->SetPause(true);
    }
}