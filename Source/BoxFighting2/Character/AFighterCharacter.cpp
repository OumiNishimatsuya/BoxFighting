// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/AFighterCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/FighterCombatComponent.h"
#include "Components/BoxComponent.h"

// Sets default values
AAFighterCharacter::AAFighterCharacter()
{
 	PrimaryActorTick.bCanEverTick = false;

	// キャラの移動設定
	GetCharacterMovement()->MaxWalkSpeed = 600.0f;
	// ジャンプ設定
	GetCharacterMovement()->JumpZVelocity = 600.0f;
	
	// 重力設定
	GetCharacterMovement()->GravityScale = 1.0f;

	// キャラクターの回転を移動方向に適用しない
	bUseControllerRotationYaw = false;

	// コンバットコンポ―ネントを追加
	CombatComponent = CreateDefaultSubobject< UFighterCombatComponent>(TEXT("CombatComponent"));

	// 攻撃判定
	AttackHitbox = CreateDefaultSubobject<UBoxComponent>(
		TEXT("AttackHitbox")
	);

	AttackHitbox->SetupAttachment(GetRootComponent());
	AttackHitbox->SetBoxExtent(FVector(30.f, 30.f, 30.f));

	AttackHitbox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AttackHitbox->SetCollisionObjectType(ECC_GameTraceChannel1);
	AttackHitbox->SetCollisionResponseToAllChannels(ECR_Ignore);

	AttackHitbox->SetCollisionResponseToChannel(
		ECC_GameTraceChannel2,
		ECR_Overlap
	);

	AttackHitbox->SetGenerateOverlapEvents(true);


	// 被弾判定
	Hurtbox = CreateDefaultSubobject<UBoxComponent>(
		TEXT("Hurtbox")
	);

	Hurtbox->SetupAttachment(GetRootComponent());
	Hurtbox->SetBoxExtent(FVector(40.f, 30.f, 80.f));

	Hurtbox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Hurtbox->SetCollisionObjectType(ECC_GameTraceChannel2);
	Hurtbox->SetCollisionResponseToAllChannels(ECR_Ignore);

	Hurtbox->SetCollisionResponseToChannel(
		ECC_GameTraceChannel1,
		ECR_Overlap
	);

	Hurtbox->SetGenerateOverlapEvents(true);
}

// Called when the game starts or when spawned
void AAFighterCharacter::BeginPlay()
{
	Super::BeginPlay();
	

	UE_LOG(LogTemp, Warning, TEXT("Attack ObjectType: %d"),
		AttackHitbox->GetCollisionObjectType());

	UE_LOG(LogTemp, Warning, TEXT("Hurtbox ObjectType: %d"),
		Hurtbox->GetCollisionObjectType());

	UE_LOG(LogTemp, Warning, TEXT("Attack -> Hurt Response: %d"),
		AttackHitbox->GetCollisionResponseToChannel(ECC_GameTraceChannel2));

	UE_LOG(LogTemp, Warning, TEXT("Hurt -> Attack Response: %d"),
		Hurtbox->GetCollisionResponseToChannel(ECC_GameTraceChannel1));

	UE_LOG(LogTemp, Warning, TEXT("Attack Collision Enabled: %d"),
		AttackHitbox->GetCollisionEnabled());

	UE_LOG(LogTemp, Warning, TEXT("Hurt Collision Enabled: %d"),
		Hurtbox->GetCollisionEnabled());
}

void AAFighterCharacter::OnAttackHitboxBeginOvelap(UPrimitiveComponent* pOverlappedComponent, AActor* pOtherActor, UPrimitiveComponent* pOtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("呼ばれたあああああ"));
	if (!pOtherActor || pOtherActor == this)
	{
		UE_LOG(LogTemp, Warning, TEXT("自分じゃないよおおおおおお"));
		return;  // 他のアクターがない、または他のアクターが自分である！
	}

	UE_LOG(LogTemp, Warning, TEXT("OtherActor Name: %s"),
		*pOtherActor->GetName());

	UE_LOG(LogTemp, Warning, TEXT("OtherActor Class: %s"),
		*pOtherActor->GetClass()->GetName());

	UE_LOG(LogTemp, Warning, TEXT("OtherComp Name: %s"),
		pOtherComp ? *pOtherComp->GetName() : TEXT("nullptr"));

	UE_LOG(LogTemp, Warning, TEXT("OtherComp Owner: %s"),
		pOtherComp && pOtherComp->GetOwner()
		? *pOtherComp->GetOwner()->GetName()
		: TEXT("nullptr"));

	AAFighterCharacter* pEnemy = Cast<AAFighterCharacter>(pOtherActor);

	if (!pEnemy)
	{
		UE_LOG(LogTemp, Warning, TEXT("敵が見つからないよおおおお"));
		return;  // 敵が見つからない！
	}

	if (pOtherComp != pEnemy->Hurtbox)
	{
		UE_LOG(LogTemp, Warning, TEXT("コンポーネント所有者が不一致"));
		return;  // 当たり判定のコンポーネント所有者が不一致！！
	}

	UE_LOG(LogTemp, Warning, TEXT("こうげきがめいちゅうした!!"));
}

void AAFighterCharacter::Move(const FVector2D& Input)
{
	AddMovementInput(GetActorRightVector(), Input.X);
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

}

// Called to bind functionality to input
void AAFighterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}
