// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/FighterPlayerController.h"

#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "../Character/AFighterCharacter.h"
#include "EnhancedInputSubsystems.h"

AFighterPlayerController::AFighterPlayerController()
{
    UE_LOG(LogTemp, Warning, TEXT("★ AFighterPlayerController Constructor ★"));

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            10.0f,
            FColor::Red,
            TEXT("Controller Constructor!")
        );
    }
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
}

void AFighterPlayerController::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(LogTemp, Warning, TEXT("★ AFighterPlayerController BeginPlay ★"));

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            5.0f,
            FColor::Green,
            TEXT("Controller BeginPlay!")
        );
    }

    /*ULocalPlayer* LocalPlayer = GetLocalPlayer();
    if (!LocalPlayer) return;

    UEnhancedInputLocalPlayerSubsystem* Subsystem =
        LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();

    if (Subsystem)
    {
        Subsystem->AddMappingContext(IMC_Default, 0);
    }*/
}

void AFighterPlayerController::Move(const FInputActionValue& Value)
{
    // 入力値
    const FVector2D Input = Value.Get<FVector2D>();

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("★ Move Called! X=%f Y=%f ★"),
        Input.X,
        Input.Y
    );

	AAFighterCharacter* pCharacter = Cast<AAFighterCharacter>(GetPawn());
	if (!pCharacter)
	{
		return;  // キャラクター見つからないので無視
	}

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("Move Input: X=%f Y=%f"),
        Input.X,
        Input.Y
    );

    if (!pCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("FighterCharacter is nullptr"));
        return;
    }

    pCharacter->Move(Input);
}

void AFighterPlayerController::Jump()
{
}

void AFighterPlayerController::Attack()
{
}
