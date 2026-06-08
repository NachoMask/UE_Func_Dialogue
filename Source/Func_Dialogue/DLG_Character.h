// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DLG_Character.generated.h"

class UCameraComponent;

UCLASS()
class FUNC_DIALOGUE_API ADLG_Character : public ACharacter
{
	GENERATED_BODY()

public:
	ADLG_Character();

public:
	/** Input Actions */
	void MoveAction(FVector2D Value);
	void CameraAction(FVector2D Value);

protected:
	UPROPERTY(VisibleAnywhere, Category = "DLG")
	TObjectPtr<UCameraComponent> CameraComponent;
};
