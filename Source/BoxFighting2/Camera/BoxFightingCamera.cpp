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
	const FVector loc1 = LocalCharacter1P->GetActorLocation();
	const FVector loc2 = LocalCharacter2P->GetActorLocation();
	// プレイヤー間の中間地点
	const FVector midPoint = (loc1 + loc2) / 2.0;
	// プレイヤー間の距離
	const FVector playerDistance = loc2 - loc1;
	// プレイヤー1から2へのベクトル
	const FVector player1ToPlayer2 = (playerDistance).GetSafeNormal();
	// プレイヤー間のベクトルに平行な向き
	const FVector dir = FVector::CrossProduct(player1ToPlayer2,FVector::UnitZ());

	// カメラの向きを設定
	const FQuat targetQuat = FRotationMatrix::MakeFromX(dir).ToQuat();
	SetActorRotation(targetQuat);
	// プレイヤーがカメラに収まるよう調整していく
	if (UCameraComponent* CameraComp = GetCameraComponent())
	{
		const FVector cameraForward = GetActorForwardVector().GetSafeNormal();
		const FVector cameraRight = GetActorRightVector().GetSafeNormal();
		const FVector cameraUp = GetActorUpVector().GetSafeNormal();

		// 二人の距離を、カメラのRight/Up/Forwardに射影
		
		// X方向の開き具合
		const float spreadX = FMath::Abs(FVector::DotProduct(playerDistance, cameraRight));
		// Y方向の開き具合
		const float spreadY = FMath::Abs(FVector::DotProduct(playerDistance, cameraUp));
		// Z方向の開き具合
		const float spreadZ = FMath::Abs(FVector::DotProduct(playerDistance, cameraForward));
		UE_LOG(LogTemp, Warning, TEXT("SpreadX %.2f SpreadY %.2f SpreadZ %.2f"),spreadX,spreadY,spreadZ);

		
		// field of view をもとに、プレイヤーが収まる距離を計算
		float fovH = FMath::DegreesToRadians(CameraComp->FieldOfView);
		const float aspectRatio = CameraComp->AspectRatio;
		const float fovV = 2.0f * FMath::Atan(FMath::Tan(fovH * 0.5f) / aspectRatio);

		const float padding = 1.2f;
		// 開き具合の半分 * 予約
		const float halfSpanX = (spreadX * 0.5f) * padding;
		const float halfSpanY = (spreadY * 0.5f) * padding;

		// tan(fov/2) = y/x
		// x = y / tan(fov/2) 
		const float tanForX = FMath::Max(FMath::Tan(fovH * 0.5f), KINDA_SMALL_NUMBER);
		// 二人を画面左右に収めるのに必要な距離
		const float distForX = halfSpanX / tanForX;
		const float tanForY = FMath::Max(FMath::Tan(fovV * 0.5f), KINDA_SMALL_NUMBER);
		// 二人を画面上下に収めるのに必要な距離
		const float distForY = halfSpanY / tanForY;

		const float maxSpread = FMath::Max(spreadX, spreadY);
		// 広げる必要があるか計算
		const float effectiveSpread = FMath::Max(maxSpread - SpreadThreshold, 0.0f);

		float targetDistance = BaseDistance;
		if (effectiveSpread > 0.0f)
		{
			// 広げる必要あり!
			const float requiredDist = FMath::Max(distForX, distForY);
			targetDistance = FMath::Max(BaseDistance, requiredDist);
		}
		
		// プレイヤーを収まる座標を計算

		FVector cameraPos = GetActorLocation();
		FVector newLoc = FVector(midPoint.X, midPoint.Y, midPoint.Z ) - cameraForward * targetDistance;
		SetActorLocation(newLoc);
	}

}
