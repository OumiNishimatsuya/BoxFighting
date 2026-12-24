// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Components/FighterCombatComponent.h"
#include "Data/FighterAttackData.h"
#include "../AFighterCharacter.h"
#include "Components/BoxComponent.h"

// Sets default values for this component's properties
UFighterCombatComponent::UFighterCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}

void UFighterCombatComponent::Attack(EAttackType Type)
{
	HitActors.Empty();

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

	UWorld* pWorld = GetWorld();
	if (!pWorld)
	{
		return;
	}

	const float StartupTime = pAttackData->StartupFrames / 60.0f;
	const float ActiveTime = pAttackData->ActiveFrames / 60.0f;

	// 攻撃を登録
	pWorld->GetTimerManager().SetTimer(
		StartupTimerHandle,
		this,
		&UFighterCombatComponent::EnabledHitBox,
		StartupTime,
		false);
	pWorld->GetTimerManager().SetTimer(
		ActionTimerHandle,
		this,
		&UFighterCombatComponent::DisableHitBox,
		StartupTime + ActiveTime,
		false);

	UE_LOG(LogTemp, Warning,
		TEXT("Damage: %d / Startup: %d / Active: %d / Recovery: %d"),
		pAttackData->Damage,
		pAttackData->StartupFrames,
		pAttackData->ActiveFrames,
		pAttackData->RecoveryFrames);

	CurrentAttackData = pAttackData;
}

void UFighterCombatComponent::EnabledHitBox()
{
	if (UBoxComponent* pHitBox = GetOwnerHitbox())
	{
		pHitBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}
}

void UFighterCombatComponent::DisableHitBox()
{
	if (UBoxComponent* pHitBox = GetOwnerHitbox())
	{
		pHitBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}


bool UFighterCombatComponent::RegisterHit(AActor* pTarget)
{
	if (!pTarget)
	{
		return false;
	}

	if (HitActors.Contains(pTarget))
	{
		return false;  // 既に含まれる
	}

	HitActors.Add(pTarget);

	return true;
}

// Called when the game starts
void UFighterCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	DisableHitBox();  // 最初は当たり判定消しとく
}

UBoxComponent* UFighterCombatComponent::GetOwnerHitbox() const
{
	AAFighterCharacter* pCharacter = Cast<AAFighterCharacter>(GetOwner());

	if (!pCharacter)
	{
		return nullptr;  // キャラクター取得できん
	}

	return pCharacter->AttackHitbox;
}

int32 UFighterCombatComponent::GetCurrentAttackDamage() const
{
	if (!CurrentAttackData)
	{
		return 0;
	}

	return CurrentAttackData->Damage;
}

// Called every frame
void UFighterCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

