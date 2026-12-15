// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/AFighterCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/FighterCombatComponent.h"

// Sets default values
AAFighterCharacter::AAFighterCharacter()
{
 	PrimaryActorTick.bCanEverTick = false;

	// キャラの移動設定
	GetCharacterMovement()->MaxWalkSpeed = 600.0f;
	// ジャンプ設定
	GetCharacterMovement()->JumpZVelocity = 600.0f;
	
	// 重力設定
	GetCharacterMovement()->GravityScale = 1.0f;

	// キャラクターの回転を移動方向に適用しない
	bUseControllerRotationYaw = false;

	// コンバットコンポ―ネントを追加
	CombatComponent = CreateDefaultSubobject< UFighterCombatComponent>(TEXT("CombatComponent"));
}

// Called when the game starts or when spawned
void AAFighterCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AAFighterCharacter::Move(const FVector2D& Input)
{
	AddMovementInput(GetActorRightVector(), Input.X);
}

void AAFighterCharacter::JumpStart()
{
	Jump();
}

void AAFighterCharacter::AttackStart(EAttackType Type)
{
	if (!CombatComponent)
	{
		return;  // コンバットコンポーネント持っていないなら無視
	}

	CombatComponent->Aattack(Type);
}

// Called every frame
void AAFighterCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AAFighterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}
