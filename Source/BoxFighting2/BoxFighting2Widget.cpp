// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxFighting2Widget.h"

//#include "VHealthComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "TimerManager.h"
#include "Engine/World.h"

void UBoxFighting2Widget::OnHealthChanged(float NewHealth, float MaxHealth)
{
	if (HealthBar_P1)
	{
		HealthBar_P1->SetPercent(NewHealth / MaxHealth);
	}
	if (HealthBar_P2)
	{
		HealthBar_P2->SetPercent(NewHealth / MaxHealth);
	}
}

//引数に指定された秒数でカウントダウンを開始する関数
void UBoxFighting2Widget::StartCountdown(float InDurationSeconds)
{
	RemainingTime = FMath::Max(0.0f, InDurationSeconds);
	RefreshDisplay();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(TimerHandle, this, &UBoxFighting2Widget::UpdateTimer, UpdateInterval, true);
	}
}

//タイマーを停止する関数
void UBoxFighting2Widget::StopTimer()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(TimerHandle);
	}
}

void UBoxFighting2Widget::NativeDestruct()
{
	StopTimer();
	Super::NativeDestruct();
}

void UBoxFighting2Widget::UpdateTimer()
{
	RemainingTime -= UpdateInterval;
	if (RemainingTime <= 0.0f)
	{
		RemainingTime = 0.0f;
		StopTimer();
	}
	RefreshDisplay();
}

void UBoxFighting2Widget::RefreshDisplay()
{
	if (TimerText)
	{
		int32 Minutes = FMath::FloorToInt(RemainingTime / 60.0f);
		int32 Seconds = FMath::FloorToInt(RemainingTime) % 60;
		FString TimeString = FString::Printf(TEXT("%02d:%02d"), Minutes, Seconds);
		TimerText->SetText(FText::FromString(TimeString));
	}
}

//void UBoxFighting2Widget::SetTargetHealthComponent(UVHealthComponent* NewTargetHealthComponent)
//{
//	if (TargetHealthComponent.IsValid())
//	{
//		TargetHealthComponent->OnHealthChanged.RemoveDynamic(this, &UBoxFighting2Widget::OnHealthChanged);
//	}
//	TargetHealthComponent = NewTargetHealthComponent;
//	if (TargetHealthComponent.IsValid())
//	{
//		TargetHealthComponent->OnHealthChanged.AddDynamic(this, &UBoxFighting2Widget::OnHealthChanged);
//	}
//}