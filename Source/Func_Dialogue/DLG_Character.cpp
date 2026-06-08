// Fill out your copyright notice in the Description page of Project Settings.


#include "DLG_Character.h"

#include "Camera\CameraComponent.h"

// Sets default values
ADLG_Character::ADLG_Character()
{
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComponent->SetupAttachment(RootComponent);
	CameraComponent->bUsePawnControlRotation = true;

	CameraComponent->bEnableFirstPersonFieldOfView = true;
	CameraComponent->bEnableFirstPersonScale = true;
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
