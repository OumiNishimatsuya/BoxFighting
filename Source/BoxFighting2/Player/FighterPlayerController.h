// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"

class UInputAction;
class UInputMappingContext;

#include "FighterPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class BOXFIGHTING2_API AFighterPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	AFighterPlayerController();

	virtual void SetupInputComponent() override;

	virtual void BeginPlay() override;
	//virtual void Tick(float deltaTime) override;

	void Move(const FInputActionValue& Value);
	void MoveEnd(const FInputActionValue& Value);
	void Jump();
	void Attack();

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> AttackAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

private:
	bool pressedDown{};  /// 下方向への入力が入っているか true / false
};
