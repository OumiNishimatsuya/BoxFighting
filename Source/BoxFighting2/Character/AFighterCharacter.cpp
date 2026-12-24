// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/AFighterCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/FighterCombatComponent.h"
#include "Components/BoxComponent.h"
#include "Components/FighterHealthComponent.h"
#include "DrawDebugHelpers.h"

// Sets default values
AAFighterCharacter::AAFighterCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// キャラの移動設定
	GetCharacterMovement()->MaxWalkSpeed = 600.0f;
	// ジャンプ設定
	GetCharacterMovement()->JumpZVelocity = 600.0f;
	
	// 重力設定
	GetCharacterMovement()->GravityScale = 1.0f;

	// キャラクターの回転を移動方向に適用しない
	bUseControllerRotationYaw = false;

	// コンバットコンポ―ネントを追加
	CombatComponent = CreateDefaultSubobject<UFighterCombatComponent>(TEXT("CombatComponent"));

	HealthComponent = CreateDefaultSubobject<UFighterHealthComponent>(TEXT("HealthComponent"));
	// 攻撃判定
	AttackHitbox = CreateDefaultSubobject<UBoxComponent>(TEXT("AttackHitbox"));

	AttackHitbox->SetupAttachment(GetRootComponent());
	AttackHitbox->SetBoxExtent(FVector(30.f, 30.f, 30.f));

	AttackHitbox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	/*
	AttackHitbox->SetCollisionObjectType(ECC_GameTraceChannel1);
	AttackHitbox->SetCollisionResponseToAllChannels(ECR_Ignore);

	AttackHitbox->SetCollisionResponseToChannel(
		ECC_GameTraceChannel2,
		ECR_Overlap
	);*/

	// 自分のクラスでOnAttackHitboxBeginOvelapを読んじゃう
	AttackHitbox->OnComponentBeginOverlap.AddDynamic(
		this,
		&AAFighterCharacter::OnAttackHitboxBeginOvelap
	);
	AttackHitbox->SetGenerateOverlapEvents(true);

	// 被弾判定
	Hurtbox = CreateDefaultSubobject<UBoxComponent>(TEXT("Hurtbox"));

	Hurtbox->SetupAttachment(GetRootComponent());
	Hurtbox->SetBoxExtent(FVector(40.f, 30.f, 80.f));

	Hurtbox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	/*
	Hurtbox->SetCollisionObjectType(ECC_GameTraceChannel2);
	Hurtbox->SetCollisionResponseToAllChannels(ECR_Ignore);

	Hurtbox->SetCollisionResponseToChannel(
		ECC_GameTraceChannel1,
		ECR_Overlap
	);*/

	// 自分のクラスでOnAttackHitboxBeginOvelapを読んじゃう
	Hurtbox->OnComponentBeginOverlap.AddDynamic(
		this,
		&AAFighterCharacter::OnAttackHitboxBeginOvelap
	);
	Hurtbox->SetGenerateOverlapEvents(true);
}

// Called when the game starts or when spawned
void AAFighterCharacter::BeginPlay()
{
	Super::BeginPlay();

	SetActorTickEnabled(true);

	DrawDebugBox(
		GetWorld(),
		AttackHitbox->GetComponentLocation(),
		AttackHitbox->GetScaledBoxExtent(),
		AttackHitbox->GetComponentQuat(),
		FColor::Red,
		true,
		3.f,
		0,
		2.f
	);

	DrawDebugBox(
		GetWorld(),
		Hurtbox->GetComponentLocation(),
		Hurtbox->GetScaledBoxExtent(),
		Hurtbox->GetComponentQuat(),
		FColor::Blue,
		true,
		3.f,
		0,
		2.f
	);

	AttackHitbox->UpdateOverlaps();
	Hurtbox->UpdateOverlaps();

	//BodyIn
}

void AAFighterCharacter::OnAttackHitboxBeginOvelap(UPrimitiveComponent* pOverlappedComponent, AActor* pOtherActor, UPrimitiveComponent* pOtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!pOtherActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("当たった相手にアクターがない"));
		return;
	}
	if (pOtherActor == this)
	{
		//UE_LOG(LogTemp, Warning, TEXT("自分自身のアクターに当たったよ"));
		return;  // 他のアクターがない、または他のアクターが自分である！
	}

	/*UE_LOG(LogTemp, Warning, TEXT("OtherActor Name: %s"),
		*pOtherActor->GetName());

	UE_LOG(LogTemp, Warning, TEXT("OtherActor Class: %s"),
		*pOtherActor->GetClass()->GetName());

	UE_LOG(LogTemp, Warning, TEXT("OtherComp Name: %s"),
		pOtherComp ? *pOtherComp->GetName() : TEXT("nullptr"));

	UE_LOG(LogTemp, Warning, TEXT("OtherComp Owner: %s"),
		pOtherComp && pOtherComp->GetOwner()
		? *pOtherComp->GetOwner()->GetName()
		: TEXT("nullptr"));*/

	AAFighterCharacter* pEnemy = Cast<AAFighterCharacter>(pOtherActor);

	if (!pEnemy)
	{
		//UE_LOG(LogTemp, Warning, TEXT("敵が見つからないよおおおお"));
		return;  // 敵が見つからない！
	}

	if (pOtherComp != pEnemy->Hurtbox)
	{
		//UE_LOG(LogTemp, Warning, TEXT("コンポーネント所有者が不一致"));
		return;  // 当たり判定のコンポーネント所有者が不一致！！
	}

	// 最初の1回だけ
	if (CombatComponent && CombatComponent->RegisterHit(pEnemy))
	{
		UE_LOG(LogTemp, Warning, TEXT("こうげきがめいちゅうした!!"));
		const int32 Damage = CombatComponent->GetCurrentAttackDamage();

		if (pEnemy->HealthComponent)
		{
			pEnemy->HealthComponent->ApplyDamage(Damage);
		}
	}
}

void AAFighterCharacter::Move(const FVector2D& Input)
{
	AddMovementInput(GetActorForwardVector(), Input.X);
}

void AAFighterCharacter::JumpStart()
{
	Jump();
}

void AAFighterCharacter::AttackStart(EAttackType Type)
{
	if (!CombatComponent)
	{
		return;  // コンバットコンポーネント持っていないなら無視
	}

	CombatComponent->Attack(Type);
}

// Called every frame
void AAFighterCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 攻撃判定
	DrawDebugBox(
		GetWorld(),
		AttackHitbox->GetComponentLocation(),
		AttackHitbox->GetScaledBoxExtent(),
		AttackHitbox->GetComponentQuat(),
		FColor::Magenta,
		false,
		0.f,
		0,
		2.f
	);

	// 被弾判定
	DrawDebugBox(
		GetWorld(),
		Hurtbox->GetComponentLocation(),
		Hurtbox->GetScaledBoxExtent(),
		Hurtbox->GetComponentQuat(),
		FColor::Cyan,
		false,
		0.f,
		0,
		2.f
	);
}

// Called to bind functionality to input
void AAFighterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}
