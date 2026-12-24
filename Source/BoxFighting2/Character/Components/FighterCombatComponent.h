// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Combat/AttackTypes.h"

class UFighterAttackData;
class UBoxComponent;

#include "FighterCombatComponent.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BOXFIGHTING2_API UFighterCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UFighterCombatComponent();

	/// @brief 攻撃！
	/// @param Type 攻撃の種類
	void Attack(EAttackType Type);

	/// @brief ヒットボックスを有効化
	void EnabledHitBox();
	/// @brief ヒットボックスを無効か
	void DisableHitBox();

	/// @brief 攻撃した敵を登録する処理
	/// @param pTarget 
	/// @return 
	bool RegisterHit(AActor* pTarget);
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	/// @brief キャラクターのヒットボックス取得
	/// @return 
	UBoxComponent* GetOwnerHitbox() const;

public:
	/// @brief 現在の攻撃ダメージ値を取得する
	/// @return 
	int32 GetCurrentAttackDamage() const;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UFighterAttackData> PunchAttackData;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UFighterAttackData> KickAttackData;

	TSet<TWeakObjectPtr<AActor>> HitActors;  ///< 攻撃中に命中したアクターを記録

private:
	FTimerHandle StartupTimerHandle{};
	FTimerHandle ActionTimerHandle{};

	/// @brief 現在実行中の攻撃データ
	UPROPERTY()
	TObjectPtr<UFighterAttackData> CurrentAttackData = nullptr;
};
