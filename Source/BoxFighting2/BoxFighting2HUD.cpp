// Fill out your copyright notice in the Description page of Project Settings.

#include "BoxFighting2HUD.h"
#include "Blueprint/UserWidget.h"

void ABoxFighting2HUD::BeginPlay()
{
	Super::BeginPlay();

	if (!HUDWidgetClass)
	{
		return;
	}

	HUDWidget = CreateWidget<UUserWidget>(GetOwningPlayerController(),HUDWidgetClass);

	if (HUDWidget)
	{
		HUDWidget->AddToViewport();
	}
}


