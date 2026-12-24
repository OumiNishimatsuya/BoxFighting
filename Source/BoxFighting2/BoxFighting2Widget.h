//#pragma once
//
//#include "CoreMinimal.h"
//#include "Blueprint/UserWidget.h"
////#include "Components/FighterHealthComponent.h"
//#include "BoxFighting2Widget.generated.h"
//
//class UProgressBar;
//class UTextBlock;
//
//// class UVHealthComponent; ← 削除
//
//UCLASS()
//class BOXFIGHTING2_API UBoxFighting2Widget : public UUserWidget
//{
//    GENERATED_BODY()
//
//    TWeakObjectPtr<UVHealthComponent> TargetHealthComponent;
//
//    UFUNCTION()
//    void OnHealthChanged(float NewHealth, float MaxHealth);
//
//protected:
//    UPROPERTY(meta = (BindWidget))
//    TObjectPtr<UProgressBar> HealthBar_P1;
//
//    UPROPERTY(meta = (BindWidget))
//    TObjectPtr<UProgressBar> HealthBar_P2;
//
//public:
//   /* UFUNCTION(BlueprintCallable)
//    void SetTargetHealthComponent(UVHealthComponent* NewTargetHealthComponent);*/
//};