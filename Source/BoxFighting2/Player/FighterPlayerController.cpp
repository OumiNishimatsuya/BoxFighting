// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/FighterPlayerController.h"

#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "../Character/AFighterCharacter.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"

AFighterPlayerController::AFighterPlayerController()
{   
}

void AFighterPlayerController::SetupInputComponent()
{
	//Super::SetupInputComponent();
	Super::SetupInputComponent();

    UE_LOG(LogTemp, Warning, TEXT("SetupInputComponent Called!"));

    UEnhancedInputComponent* EnhancedInput =
        Cast<UEnhancedInputComponent>(InputComponent);

    if (!EnhancedInput)
    {
        UE_LOG(LogTemp, Error, TEXT("EnhancedInputComponent is nullptr"));
        return;
    }

    if (!MoveAction)
    {
        UE_LOG(LogTemp, Error, TEXT("MoveAction is nullptr"));
        return;
    }

    UE_LOG(LogTemp, Warning, TEXT("MoveAction Bind Success!"));

    EnhancedInput->BindAction(
        MoveAction,
        ETriggerEvent::Triggered,
        this,
        &AFighterPlayerController::Move
    );
    EnhancedInput->BindAction(
        MoveAction,
        ETriggerEvent::Completed,
        this,
        &AFighterPlayerController::MoveEnd
    );
    EnhancedInput->BindAction(
        JumpAction,
        ETriggerEvent::Triggered,
        this,
        &AFighterPlayerController::Jump
    );
    EnhancedInput->BindAction(
        AttackAction,
        ETriggerEvent::Completed,
        this,
        &AFighterPlayerController::Attack
    );
}

void AFighterPlayerController::BeginPlay()
{
    Super::BeginPlay();

    ULocalPlayer* LocalPlayer = GetLocalPlayer();
    if (!LocalPlayer) return;

    UEnhancedInputLocalPlayerSubsystem* Subsystem =
        LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();

    if (Subsystem && DefaultMappingContext)
    {
        Subsystem->AddMappingContext(DefaultMappingContext, 0);
    }
}

//void AFighterPlayerController::Tick(float deltaTime)
//{
//    UE_LOG(LogTemp, Error, TEXT("Func you %3.2f"), deltaTime);
//}

void AFighterPlayerController::Move(const FInputActionValue& Value)
{
    // 入力値
    const FVector2D Input = Value.Get<FVector2D>();

	AAFighterCharacter* pCharacter = Cast<AAFighterCharacter>(GetPawn());
	if (!pCharacter)
	{
        UE_LOG(LogTemp, Error, TEXT("FighterCharacter is nullptr"));
		return;  // キャラクター見つからないので無視
	}

    pCharacter->Move(Input);

    pressedDown = (Input.Y < -0.5f);
}

void AFighterPlayerController::MoveEnd(const FInputActionValue& Value)
{
    pressedDown = false;
}

void AFighterPlayerController::Jump()
{
    AAFighterCharacter* pCharacter = Cast<AAFighterCharacter>(GetPawn());
    if (!pCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("FighterCharacter is nullptr"));
        return;  // キャラクター見つからないので無視
    }

    pCharacter->JumpStart();
}

void AFighterPlayerController::Attack()
{
    AAFighterCharacter* pCharacter = Cast<AAFighterCharacter>(GetPawn());
    if (!pCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("FighterCharacter is nullptr"));
        return;  // キャラクター見つからないので無視
    }

    if (pressedDown)
    {
        pCharacter->AttackStart(EAttackType::Kick);
        pressedDown = false;

    }
    else
    {
        pCharacter->AttackStart(EAttackType::Punch);
    }
}
