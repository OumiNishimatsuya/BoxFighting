// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Components/FighterCombatComponent.h"
#include "Data/FighterAttackData.h"

// Sets default values for this component's properties
UFighterCombatComponent::UFighterCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UFighterCombatComponent::Attack(EAttackType Type)
{
	UFighterAttackData* pAttackData = nullptr;

	switch (Type)
	{
	case EAttackType::Punch:
		pAttackData = PunchAttackData;
		break;
	case EAttackType::Kick:
		pAttackData = KickAttackData;
		break;
	case EAttackType::None:
	default:
		return;
	}

	if (!pAttackData)
	{
		UE_LOG(LogTemp, Warning, TEXT("AttackData is nullptr dayo!"));
		return;
	}

	UE_LOG(LogTemp, Warning,
		TEXT("Damage: %d / Startup: %d / Active: %d / Recovery: %d"),
		pAttackData->Damage,
		pAttackData->StartupFrames,
		pAttackData->ActiveFrames,
		pAttackData->RecoveryFrames);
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

