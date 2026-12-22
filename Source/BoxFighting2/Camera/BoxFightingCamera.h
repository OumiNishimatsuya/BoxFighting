// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraActor.h"
#include "BoxFightingCamera.generated.h"

/**
 * 
 */
UCLASS()
class BOXFIGHTING2_API ABoxFightingCamera : public ACameraActor
{
	GENERATED_BODY()
public:
	ABoxFightingCamera();
	UPROPERTY(EditAnywhere,meta=(ToolTip = "基本距離 離れなければこの距離で映す"))
	int32 BaseDistance = 300;
	UPROPERTY(EditAnywhere,meta=(ToolTip="余白 プレイヤーが離れた際の、画面端とプレイヤーの余白"))
	float Padding = 1.2f;
	UPROPERTY(EditAnywhere,meta=(ToolTip="カメラを引く閾値(プレイヤー間の距離)"))
	float SpreadThreshold = 400.0f;
protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void UpdateCamera(ACharacter* LocalCharacter1P, ACharacter* LocalCharacter2P);
};
