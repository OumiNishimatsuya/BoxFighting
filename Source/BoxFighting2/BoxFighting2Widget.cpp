//// Fill out your copyright notice in the Description page of Project Settings.
//
//
//#include "BoxFighting2Widget.h"
//
//#include "VHealthComponent.h"
//#include "Components/ProgressBar.h"
//#include "Components/TextBlock.h"
//
//void UBoxFighting2Widget::OnHealthChanged(float NewHealth, float MaxHealth)
//{
//	if (HealthBar_P1)
//	{
//		HealthBar_P1->SetPercent(NewHealth / MaxHealth);
//	}
//	if (HealthBar_P2)
//	{
//		HealthBar_P2->SetPercent(NewHealth / MaxHealth);
//	}
//}
//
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