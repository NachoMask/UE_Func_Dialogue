// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DLG_PlayerController.generated.h"

class ADLG_Character;
class UInputMappingContext;
class UDLG_DialogueWidget;

UCLASS()
class FUNC_DIALOGUE_API ADLG_PlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	virtual void OnPossess(APawn* aPawn) override;
	virtual void SetupInputComponent() override;
	virtual void BeginPlay() override;

public:
	/** Dialogue */
	void EnterDialogueInputMode();
	void ExitDialogueInputMode();

protected:
	void BindActions(UInputMappingContext* Context);
	void SetupInputs(UInputMappingContext* Context);

	/** Input Action */
	/** Move */
	UFUNCTION()
	void MoveAction(const FInputActionValue& Value);

	UFUNCTION()
	void CameraAction(const FInputActionValue& Value);

	UFUNCTION()
	void InteractAction(const FInputActionValue& Value);

	/** Dialogue */
	UFUNCTION()
	void ProgressDialogueAction(const FInputActionValue& Value);

protected:
	UPROPERTY(VisibleAnywhere, Category = "DLG")
	TObjectPtr<ADLG_Character> PossessedCharacter = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "DLG|IMC")
	TObjectPtr<UInputMappingContext> MoveIMC = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "DLG|IMC")
	TObjectPtr<UInputMappingContext> DialogueIMC = nullptr;

	/** Widget */
	UPROPERTY(EditDefaultsOnly, Category = "DLG|Widget")
	TSubclassOf<UDLG_DialogueWidget> DialogueWidgetClass;

	UPROPERTY(VisibleAnywhere, Category = "DLG|Widget")
	TObjectPtr<UDLG_DialogueWidget> DialogueWidget;
};
