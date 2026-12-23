// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "BoxFighting2HUD.generated.h"

/**
 * 
 */
UCLASS()
class BOXFIGHTING2_API ABoxFighting2HUD : public AHUD
{
	GENERATED_BODY()
protected:
	virtual void BeginPlay() override;

	//// HUDのBlueprintで表示するWidget Blueprintを指定
	//UPROPERTY(EditDefaultsOnly, Category = "UI")
	//TSubclassOf<UUserWidget> HUDWidgetClass;
private:
	//// HUDのWidgetインスタンス
	//UPROPERTY()
	//TObjectPtr<UUserWidget> HUDWidget;
};
