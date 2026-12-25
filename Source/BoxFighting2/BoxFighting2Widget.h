#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
//#include "Components/FighterHealthComponent.h"
#include "BoxFighting2Widget.generated.h"
class UProgressBar;
class UTextBlock;
//
//// class UVHealthComponent; ← 削除
//
UCLASS()
class BOXFIGHTING2_API UBoxFighting2Widget : public UUserWidget
{
    GENERATED_BODY()

//    TWeakObjectPtr<UVHealthComponent> TargetHealthComponent;

    UFUNCTION()
    void OnHealthChanged(float NewHealth, float MaxHealth);

protected:
	virtual void NativeDestruct() override;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> HealthBar_P1;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> HealthBar_P2;

    //WBP側の同盟TextBlockと自動バインドされる
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TimerText;

public:
   /* UFUNCTION(BlueprintCallable)
    void SetTargetHealthComponent(UVHealthComponent* NewTargetHealthComponent);*/

	//カウントダウン開始（秒数を指定）
	UFUNCTION(BlueprintCallable)
    void StartCountdown(float InDurationSeconds);

    //タイマー停止
	UFUNCTION(BlueprintCallable)
    void StopTimer();

private:
    void UpdateTimer();
    void RefreshDisplay();

    FTimerHandle TimerHandle;
	float RemainingTime = 0.0f;
	const float UpdateInterval = 0.1f; // タイマーの更新間隔（秒）
};