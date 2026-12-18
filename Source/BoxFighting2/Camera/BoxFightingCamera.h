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
	UPROPERTY(EditAnywhere)
	int32 Distance = 5;
protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void UpdateCamera(ACharacter* LocalCharacter1P, ACharacter* LocalCharacter2P);
};
