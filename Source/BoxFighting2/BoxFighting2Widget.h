// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BoxFighting2Widget.generated.h"

class UProgressBar;
class UTextBlock;
class UVHealthComponent;

/**
 * 
 */
UCLASS()
class BOXFIGHTING2_API UBoxFighting2Widget : public UUserWidget
{
	GENERATED_BODY()
	TWeakObjectPtr<UVHealthComponent> TargetHealthComponent;

	UFUNCTION()
	void OnHealthChanged(float NewHealth, float MaxHealth);
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar_P1;
	//UPROPERTY(meta = (BindWidget))
	//TObjectPtr<UTextBlock> HealthText_P1;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar_P2;
	//UPROPERTY(meta = (BindWidget))
	//TObjectPtr<UTextBlock> HealthText_P2;
public:
	UFUNCTION(BlueprintCallable)
	void SetTargetHealthComponent(UVHealthComponent* NewTargetHealthComponent);
};
