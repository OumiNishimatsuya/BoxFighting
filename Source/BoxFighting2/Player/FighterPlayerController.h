// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"

class UInputAction;

#include "FighterPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class BOXFIGHTING2_API AFighterPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	virtual void SetupInputComponent() override;

	void Move(const FInputActionValue& Value);
	void Jump();
	void Attack();

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;
};
