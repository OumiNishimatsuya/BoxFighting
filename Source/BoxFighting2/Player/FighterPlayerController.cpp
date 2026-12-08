// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/FighterPlayerController.h"

#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "../Character/AFighterCharacter.h"

void AFighterPlayerController::SetupInputComponent()
{
	//Super::SetupInputComponent();
	__super::SetupInputComponent();

	UEnhancedInputComponent* pEnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);

	if (!pEnhancedInput)
	{
		UE_LOG(LogTemp, Warning, TEXT("EnhancedInputComponent is nullptr!!!"));
		return;
	}

	if (!MoveAction)
	{
		UE_LOG(LogTemp, Warning, TEXT("MoveAction is nullptr!!!"));
		return;
	}

	// エンハンスドインプットでMove関数を登録する
	pEnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFighterPlayerController::Move);
}

void AFighterPlayerController::Move(const FInputActionValue& Value)
{
	AAFighterCharacter* pCharacter = Cast<AAFighterCharacter>(GetPawn());

	if (!pCharacter)
	{
		return;  // キャラクター見つからないので無視
	}

	// 入力値
	const FVector2D INPUT = Value.Get<FVector2D>();

	pCharacter->Move(INPUT);
}

void AFighterPlayerController::Jump()
{
}

void AFighterPlayerController::Attack()
{
}
