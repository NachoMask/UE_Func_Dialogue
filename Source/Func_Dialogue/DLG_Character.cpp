// Fill out your copyright notice in the Description page of Project Settings.


#include "DLG_Character.h"

// Sets default values
ADLG_Character::ADLG_Character()
{

}

void ADLG_Character::MoveAction(FVector2D Value)
{
	float Forward = Value.Y;
	float Right = Value.X;

	AddMovementInput(GetActorForwardVector(), Forward);
	AddMovementInput(GetActorRightVector(), Right);
}