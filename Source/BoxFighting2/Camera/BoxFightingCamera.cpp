// Fill out your copyright notice in the Description page of Project Settings.


#include "Camera/BoxFightingCamera.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
ABoxFightingCamera::ABoxFightingCamera()
{
	// 毎フレームTickを実行する設定
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}
void ABoxFightingCamera::BeginPlay()
{
	Super::BeginPlay();
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (PC)
	{
		PC->SetViewTargetWithBlend(this, 0.0f);
	}
	
	if (UCameraComponent* CameraComp = GetCameraComponent())
	{
		CameraComp->bConstrainAspectRatio = false;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Could not Get Camera Component."));
	}
}

void ABoxFightingCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// プレイヤー1を取得
	ACharacter* pPlayer1 = UGameplayStatics::GetPlayerCharacter(this, 0);
	if (pPlayer1 == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Could not Get Player Character 0."));
	}
	// プレイヤー2を取得
	ACharacter* pPlayer2 = UGameplayStatics::GetPlayerCharacter(this, 1);
	if (pPlayer2 == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Could not Get Player Character 1."));
	}
	// カメラ更新
	if (pPlayer1 != nullptr && pPlayer2 != nullptr)
	{
		UpdateCamera(pPlayer1, pPlayer2);
	}
}

void ABoxFightingCamera::UpdateCamera(ACharacter* LocalCharacter1P, ACharacter* LocalCharacter2P)
{
	// プレイヤー1、2の座標
	FVector loc1 = LocalCharacter1P->GetActorLocation();
	FVector loc2 = LocalCharacter2P->GetActorLocation();
	// プレイヤー間の中間地点
	FVector midPoint = (loc1 + loc2) / 2.0;
	// プレイヤー間の距離
	FVector playerDistance = loc2 - loc1;
	// プレイヤー1から2へのベクトル
	FVector player1ToPlayer2 = (playerDistance).GetSafeNormal();
	// プレイヤー間のベクトルに平行な向き
	FVector dir = FVector::CrossProduct(player1ToPlayer2,FVector::UnitZ());

	// カメラの向きを設定
	FQuat targetQuat = FRotationMatrix::MakeFromX(dir).ToQuat();
	SetActorRotation(targetQuat);
	// プレイヤーがカメラに収まるよう調整していく
	if (UCameraComponent* CameraComp = GetCameraComponent())
	{
		// field of view をもとに、プレイヤーが収まる距離を計算
		float fov = FMath::DegreesToRadians(CameraComp->FieldOfView);
		float distance = playerDistance.GetAbsMax() / FMath::Sin(fov / 2.0f);
		// プレイヤーを収まる座標を計算
		FVector cameraForward =  GetActorForwardVector();
		FVector newLoc = FVector(midPoint.X, midPoint.Y, midPoint.Z ) - cameraForward * distance;
		SetActorLocation(newLoc);
	}

}
