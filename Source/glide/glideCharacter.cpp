#include "glideCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "DrawDebugHelpers.h"

AglideCharacter::AglideCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	auto* MoveComp = GetCharacterMovement();
	MoveComp->bOrientRotationToMovement = true;
	MoveComp->RotationRate = FRotator(0, 500, 0);
	MoveComp->JumpZVelocity = 500.f;
	MoveComp->AirControl = 0.35f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom);
	FollowCamera->bUsePawnControlRotation = false;

	GliderMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GliderMesh"));
	GliderMesh->SetupAttachment(RootComponent);
	GliderMesh->SetVisibility(false);
}

void AglideCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AglideCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bIsGliding)
	{
		UpdateGlide(DeltaSeconds);
	}
}

void AglideCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		Input->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		Input->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AglideCharacter::Move);
		Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &AglideCharacter::Look);

		Input->BindAction(GlideAction, ETriggerEvent::Started, this, &AglideCharacter::ToggleGlide);
	}
}

/* Input */

void AglideCharacter::Move(const FInputActionValue& Value)
{
	FVector2D Axis = Value.Get<FVector2D>();
	DoMove(Axis.X, Axis.Y);
}

void AglideCharacter::Look(const FInputActionValue& Value)
{
	FVector2D Axis = Value.Get<FVector2D>();
	DoLook(Axis.X, Axis.Y);
}

void AglideCharacter::DoMove(float Right, float Forward)
{
	if (AController* PC = GetController())
	{
		const FRotator Rot = PC->GetControlRotation();
		const FRotator YawRot(0, Rot.Yaw, 0);

		AddMovementInput(FRotationMatrix(YawRot).GetUnitAxis(EAxis::X), Forward);
		AddMovementInput(FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y), Right);
	}
}

void AglideCharacter::DoLook(float Yaw, float Pitch)
{
	AddControllerYawInput(Yaw);
	AddControllerPitchInput(Pitch);
}

/* Glide */

void AglideCharacter::ToggleGlide()
{
	bIsGliding ? StopGlide() : StartGlide();
}

void AglideCharacter::StartGlide()
{
	if (bIsGliding || !CanStartGlide())
		return;

	SaveMovementSettings();
	bIsGliding = true;

	auto* MoveComp = GetCharacterMovement();
	MoveComp->GravityScale = 0.f;
	MoveComp->AirControl = 1.0f;
	MoveComp->BrakingDecelerationFalling = 300.f;

	GliderMesh->SetVisibility(true);
}

void AglideCharacter::StopGlide()
{
	if (!bIsGliding)
		return;

	bIsGliding = false;
	RestoreMovementSettings();
	GliderMesh->SetVisibility(false);
}

bool AglideCharacter::CanStartGlide() const
{
	if (!GetCharacterMovement()->IsFalling())
		return false;

	FHitResult Hit;
	FVector Start = GetActorLocation();
	FVector End = Start - FVector(0, 0, MinGlideHeight);

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		Hit, Start, End, ECC_Visibility, Params);

	DrawDebugLine(GetWorld(), Start, End, bHit ? FColor::Red : FColor::Green, false, 1.f);

	return !bHit;
}

void AglideCharacter::UpdateGlide(float DeltaSeconds)
{
	auto* MoveComp = GetCharacterMovement();
	MoveComp->Velocity.Z = -GlideDescendRate;

	if (MoveComp->IsWalking())
	{
		StopGlide();
	}
}

void AglideCharacter::SaveMovementSettings()
{
	auto* MoveComp = GetCharacterMovement();
	SavedGravityScale = MoveComp->GravityScale;
	SavedAirControl = MoveComp->AirControl;
	SavedMaxWalkSpeed = MoveComp->MaxWalkSpeed;
	SavedBrakingDecelFalling = MoveComp->BrakingDecelerationFalling;
	SavedRotationRate = MoveComp->RotationRate;
}

void AglideCharacter::RestoreMovementSettings()
{
	auto* MoveComp = GetCharacterMovement();
	MoveComp->GravityScale = SavedGravityScale;
	MoveComp->AirControl = SavedAirControl;
	MoveComp->MaxWalkSpeed = SavedMaxWalkSpeed;
	MoveComp->BrakingDecelerationFalling = SavedBrakingDecelFalling;
	MoveComp->RotationRate = SavedRotationRate;
}
