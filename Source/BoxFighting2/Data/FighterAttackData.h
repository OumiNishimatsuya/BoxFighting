// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "FighterAttackData.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class BOXFIGHTING2_API UFighterAttackData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/// @brief 攻撃力
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack")
	int32 Damage{ 10 };
	
	/// @brief 攻撃の発生フレーム
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack")
	int32 StartupFrames{ 5 };
	
	/// @brief 攻撃判定が持続するフレーム
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack")
	int32 ActiveFrames{ 3 };
	
	/// @brief 攻撃後の硬直フレーム
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack")
	int32 RecoveryFrames{ 10 };


};
