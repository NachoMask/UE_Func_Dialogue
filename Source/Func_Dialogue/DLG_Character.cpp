// Fill out your copyright notice in the Description page of Project Settings.


#include "DLG_Character.h"

#include "Camera\CameraComponent.h"
#include "Interface\DLG_InteractableInterface.h"

// Sets default values
ADLG_Character::ADLG_Character()
{
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComponent->SetupAttachment(RootComponent);
	CameraComponent->bUsePawnControlRotation = true;

	CameraComponent->bEnableFirstPersonFieldOfView = true;
	CameraComponent->bEnableFirstPersonScale = true;
}

void ADLG_Character::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UpdateCameraFocus();
}

void ADLG_Character::MoveAction(FVector2D Value)
{
	float Forward = Value.Y;
	float Right = Value.X;

	AddMovementInput(GetActorForwardVector(), Forward);
	AddMovementInput(GetActorRightVector(), Right);
}

void ADLG_Character::CameraAction(FVector2D Value)
{
	float Right = Value.X;
	float Up = Value.Y;

	AddControllerYawInput(Right);
	AddControllerPitchInput(Up);
}

void ADLG_Character::InteractAction()
{
	if (IDLG_InteractableInterface* Interactable = Cast<IDLG_InteractableInterface>(FocusedActor))
	{
		Interactable->Interact();
	}
}

void ADLG_Character::UpdateCameraFocus()
{
	FVector Start = CameraComponent->GetComponentLocation();
	FRotator Rot = CameraComponent->GetComponentRotation();
	FVector End = Start + (Rot.Vector() * CameraFocusDistance);

	FHitResult Result;
	FCollisionQueryParams Params;

	bool bHit = GetWorld()->LineTraceSingleByChannel(OUT Result,
		Start, End, ECollisionChannel::ECC_Visibility, Params);

	ChangeFocusedActor(Result.GetActor());
}

void ADLG_Character::ChangeFocusedActor(AActor* NewActor)
{
	if (NewActor == nullptr)
	{
		if (IDLG_InteractableInterface* OldFocused = Cast<IDLG_InteractableInterface>(FocusedActor))
		{
			OldFocused->HideOutline();
		}
	}
	else if (FocusedActor != NewActor)
	{
		if (IDLG_InteractableInterface* OldFocused = Cast<IDLG_InteractableInterface>(FocusedActor))
		{
			OldFocused->HideOutline();
		}
		if (IDLG_InteractableInterface* NewFocused = Cast<IDLG_InteractableInterface>(NewActor))
		{
			NewFocused->ShowOutline();
		}
	}

	FocusedActor = NewActor;
}
