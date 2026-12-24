
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FighterHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOnHealthChanged,
    float, CurrentHealth,
    float, MaxHealth
);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class BOXFIGHTING2_API UFighterHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFighterHealthComponent();

protected:
    virtual void BeginPlay() override;

    // 最大HP
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Health")
    float MaxHealth = 100.f;

    // 現在HP
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
    float CurrentHealth = 100.f;

public:
    // HPが変化したときの通知
    UPROPERTY(BlueprintAssignable, Category = "Health")
    FOnHealthChanged OnHealthChanged;

    // ダメージを受ける
    UFUNCTION(BlueprintCallable, Category = "Health")
    void ApplyDamage(float Damage);

    // HPを取得
    UFUNCTION(BlueprintPure, Category = "Health")
    float GetCurrentHealth() const { return CurrentHealth; }

    // 最大HPを取得
    UFUNCTION(BlueprintPure, Category = "Health")
    float GetMaxHealth() const { return MaxHealth; }

    // 死亡判定
    UFUNCTION(BlueprintPure, Category = "Health")
    bool IsDead() const { return CurrentHealth <= 0.f; }
};
