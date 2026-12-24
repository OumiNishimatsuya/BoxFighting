
#include "Character/Components/FighterHealthComponent.h"

UFighterHealthComponent::UFighterHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UFighterHealthComponent::BeginPlay()
{
    Super::BeginPlay();

    CurrentHealth = MaxHealth;

    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void UFighterHealthComponent::ApplyDamage(float Damage)
{
    if (Damage <= 0.f || IsDead())
    {
        return;
    }

    CurrentHealth = FMath::Clamp(
        CurrentHealth - Damage,
        0.f,
        MaxHealth
    );

    UE_LOG(LogTemp, Warning, TEXT("HP: %f / %f"), CurrentHealth, MaxHealth);

    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

    if (IsDead())
    {
        UE_LOG(LogTemp, Warning, TEXT("KO!!"));
    }
}
