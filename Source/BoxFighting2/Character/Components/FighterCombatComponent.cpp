// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Components/FighterCombatComponent.h"

// Sets default values for this component's properties
UFighterCombatComponent::UFighterCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UFighterCombatComponent::Aattack(EAttackType Type)
{
	switch (Type)
	{
	case EAttackType::Punch:
		UE_LOG(LogTemp, Warning, TEXT("パンチ！"));
		break;
	case EAttackType::Kick:
		UE_LOG(LogTemp, Warning, TEXT("キック！"));
		break;
	case EAttackType::None:
	default:
		UE_LOG(LogTemp, Warning, TEXT("無し！"));
		break;
	}
}


// Called when the game starts
void UFighterCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UFighterCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

