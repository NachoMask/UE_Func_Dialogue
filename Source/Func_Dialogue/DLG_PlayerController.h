// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DLG_PlayerController.generated.h"

class ADLG_Character;
class UInputMappingContext;

UCLASS()
class FUNC_DIALOGUE_API ADLG_PlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	virtual void OnPossess(APawn* aPawn) override;
	virtual void SetupInputComponent() override;

protected:
	void BindActions(UInputMappingContext* Context);
	void SetupInputs(UInputMappingContext* Context);

	/** Input Action */
	UFUNCTION()
	void MoveAction(const FInputActionValue& Value);

	UFUNCTION()
	void CameraAction(const FInputActionValue& Value);

	UFUNCTION()
	void InteractAction(const FInputActionValue& Value);

protected:
	UPROPERTY(VisibleAnywhere, Category = "DLG")
	TObjectPtr<ADLG_Character> PossessedCharacter = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "DLG|InputMappingContext")
	TObjectPtr<UInputMappingContext> MoveIMC = nullptr;
};
