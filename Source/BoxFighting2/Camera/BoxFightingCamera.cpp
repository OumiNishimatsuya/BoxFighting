// Fill out your copyright notice in the Description page of Project Settings.


#include "Camera/BoxFightingCamera.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
ABoxFightingCamera::ABoxFightingCamera()
{
	// 毎フレームTickを実行する設定
	PrimaryActorTick.bCanEverTick = true;
	//PrimaryActorTick.bAllowTickBatching
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.bAllowTickOnDedicatedServer = true;
	SetActorTickEnabled(true);
	UE_LOG(LogTemp, Warning, TEXT("IsActorTickEnabled: %s"), IsActorTickEnabled() ? TEXT("true") : TEXT("false"));
	UE_LOG(LogTemp, Warning, TEXT("Success ABoxFightingCamera"));
	UE_LOG(LogTemp, Warning, TEXT("CanEverTick=%d, TickFuncEnabled=%d"),
		PrimaryActorTick.bCanEverTick ? 1 : 0,
		PrimaryActorTick.IsTickFunctionEnabled() ? 1 : 0);
}
void ABoxFightingCamera::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("Success ABoxFightingCamera Begin"));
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
	ACharacter* pPlayer1 = UGameplayStatics::GetPlayerCharacter(this, 0);
	if (pPlayer1 == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Could not Get Player Character 0."));
	}
	ACharacter* pPlayer2 = UGameplayStatics::GetPlayerCharacter(this, 1);
	if (pPlayer2 == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Could not Get Player Character 1."));
	}
	if (pPlayer1 != nullptr && pPlayer2 != nullptr)
	{
		UpdateCamera(pPlayer1, pPlayer2);
		UE_LOG(LogTemp, Warning, TEXT("Success UpdateCamera"));
	}
}

void ABoxFightingCamera::UpdateCamera(ACharacter* LocalCharacter1P, ACharacter* LocalCharacter2P)
{
	FVector loc1 = LocalCharacter1P->GetActorLocation();

	FVector loc2 = LocalCharacter2P->GetActorLocation();

	FVector sub = loc1 + loc2;
	auto div = sub / 2.0;

	FVector currLoc = GetActorLocation();
	FVector newLoc = FVector(div.X, currLoc.Y, div.Z);
	SetActorLocation(newLoc);
}
