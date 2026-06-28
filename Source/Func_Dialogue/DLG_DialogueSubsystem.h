// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"

#include "Dialogue\DLG_DialogueTableRow.h"

#include "DLG_DialogueSubsystem.generated.h"

class ADLG_PlayerController;
class UDLG_DialogueTableSet;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnUpdateSpeaker, const FText& /* Speaker */);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnUpdateDialogue, const FText& /* Dialogue */);

UENUM()
enum class EDialogueState : uint8
{
	End = 0,
	Typing,
	TypingEnd
};

UCLASS()
class FUNC_DIALOGUE_API UDLG_DialogueSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	UDLG_DialogueSubsystem();

public:
	FOnUpdateSpeaker OnUpdateSpeaker;
	FOnUpdateDialogue OnUpdateDialogue;

	void RegisterPlayerController(ADLG_PlayerController* PC);

	/** Dialogue */
	void EnterDialogueMode(FName DialogueID);
	void ProgressDialogue();

protected:
	/** Dialogue */
	void SetCurrentDialogue();
	void MoveNextDialogue();
	void ExitDialogueMode();

	/** Dialogue Typing */
	void StartTyping(const FText& FullText);
	void TypingTick();
	void EndTyping();

protected:
	TObjectPtr<ADLG_PlayerController> PlayerController = nullptr;

	/** Dialogue */
	EDialogueState DialogueState = EDialogueState::End;

	TObjectPtr<UDLG_DialogueTableSet> DialogueTableSet;

	TArray<FDialogueTableRow*> CurrentDialogueTables;

	int32 CurrentRowIndex = 0;

	/** Dialogue Typing */
	float TypingInterval;
	float TypingSkipDelay;

	FString FullDialogueString;
	FString CurrentDialogueString;
	int32 TypingIndex = 0;

	bool bSkipRequested = false;
	FTimerHandle TypingTimerHandle;
};
