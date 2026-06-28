// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DLG_DialogueWidget.generated.h"

class UTextBlock;

UCLASS()
class FUNC_DIALOGUE_API UDLG_DialogueWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetSpeakerText(const FText& Speaker);
	void SetDialogueText(const FText& Dialogue);

protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SpeakerText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> DialogueText;
};
