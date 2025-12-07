#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "glideCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UStaticMeshComponent;

UCLASS()
class AglideCharacter : public ACharacter
{
	GENERATED_BODY()

	/* Components */
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, Category = "Glide")
	UStaticMeshComponent* GliderMesh;

	/* Input */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* GlideAction;

	/* Glide State */
	UPROPERTY(VisibleAnywhere, Category = "Glide")
	bool bIsGliding = false;

	UPROPERTY(EditAnywhere, Category = "Glide")
	float GlideDescendRate = 300.f;

	UPROPERTY(EditAnywhere, Category = "Glide")
	float MinGlideHeight = 300.f;

	/* Saved movement settings */
	float SavedGravityScale;
	float SavedAirControl;
	float SavedMaxWalkSpeed;
	float SavedBrakingDecelFalling;
	FRotator SavedRotationRate;

public:
	AglideCharacter();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/* Input handlers */
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	/* Glide logic */
	void ToggleGlide();
	void StartGlide();
	void StopGlide();
	bool CanStartGlide() const;
	void UpdateGlide(float DeltaSeconds);

	void SaveMovementSettings();
	void RestoreMovementSettings();

	/* Utility */
	void DoMove(float Right, float Forward);
	void DoLook(float Yaw, float Pitch);
};
