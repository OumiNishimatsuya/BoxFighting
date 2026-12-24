// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Combat/AttackTypes.h"

class UFighterCombatComponent;
class UBoxComponent;
class UFighterHealthComponent;

#include "AFighterCharacter.generated.h"


/// @brief 実際にキャラクターを動かす部分
UCLASS()
class BOXFIGHTING2_API AAFighterCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AAFighterCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnAttackHitboxBeginOvelap(
		UPrimitiveComponent* pOverlappedComponent,
		AActor* pOtherActor,
		UPrimitiveComponent* pOtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

public:	

	/// @brief 移動処理
	/// @param Input 入力
	void Move(const FVector2D& Input);

	/// @brief ジャンプ
	void JumpStart();

	/// @brief 攻撃
	void AttackStart(EAttackType Type);

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UFighterCombatComponent> CombatComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UBoxComponent> AttackHitbox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UBoxComponent> Hurtbox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UFighterHealthComponent> HealthComponent;
};
