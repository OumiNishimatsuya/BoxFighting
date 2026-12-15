#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EAttackType : uint8
{
    None  UMETA(DisplayName = "なし"),
    Punch UMETA(DisplayName = "パンチ"),
    Kick  UMETA(DisplayName = "キック")
};
