// Fill out your copyright notice in the Description page of Project Settings.


#include "DLG_DialogueSubsystem.h"

#include "Dialogue\DLG_DialogueTableSet.h"
#include "DLG_PlayerController.h"

UDLG_DialogueSubsystem::UDLG_DialogueSubsystem()
{
	static ConstructorHelpers::FObjectFinder<UDLG_DialogueTableSet>
		DTS(TEXT("/Game/Dialogue/PD_DialougeSet.PD_DialougeSet"));

	if (DTS.Object)
	{
		DialogueTableSet = DTS.Object;

		TypingInterval = DialogueTableSet->TypingInterval;
		TypingSkipDelay = DialogueTableSet->TypingSkipDelay;
	}
}

void UDLG_DialogueSubsystem::RegisterPlayerController(ADLG_PlayerController* PC)
{
	PlayerController = PC;
}

void UDLG_DialogueSubsystem::EnterDialogueMode(FName DialogueID)
{
	check(DialogueTableSet);
	check(DialogueTableSet->DialogueTables.Find(DialogueID));

	if (PlayerController)
	{
		PlayerController->EnterDialogueInputMode();

		OnUpdateSpeaker.Broadcast(FText());
		OnUpdateDialogue.Broadcast(FText());
	}

	CurrentDialogueTables.Empty();
	CurrentRowIndex = 0;

	DialogueTableSet->DialogueTables[DialogueID]->GetAllRows(TEXT("Dialogue"), CurrentDialogueTables);

	SetCurrentDialogue();
}

void UDLG_DialogueSubsystem::ProgressDialogue()
{
	switch (DialogueState)
	{
	case EDialogueState::Typing:
		bSkipRequested = true;
		break;
	case EDialogueState::TypingEnd:
		MoveNextDialogue();
		break;
	}
}

void UDLG_DialogueSubsystem::SetCurrentDialogue()
{
	const FDialogueTableRow* Row = CurrentDialogueTables[CurrentRowIndex];

	OnUpdateSpeaker.Broadcast(Row->Speaker);

	StartTyping(Row->Dialogue);
}

void UDLG_DialogueSubsystem::MoveNextDialogue()
{
	++CurrentRowIndex;

	if (CurrentRowIndex >= CurrentDialogueTables.Num())
	{
		ExitDialogueMode();
		return;
	}

	SetCurrentDialogue();
}

void UDLG_DialogueSubsystem::ExitDialogueMode()
{
	DialogueState = EDialogueState::End;

	if (PlayerController)
	{
		PlayerController->ExitDialogueInputMode();
	}
}

void UDLG_DialogueSubsystem::StartTyping(const FText& FullText)
{
	DialogueState = EDialogueState::Typing;

	FullDialogueString = FullText.ToString();
	CurrentDialogueString.Empty();
	TypingIndex = 0;
	bSkipRequested = false;

	GetWorld()->GetTimerManager().SetTimer(TypingTimerHandle, this,
		&UDLG_DialogueSubsystem::TypingTick, TypingInterval, true);
}

void UDLG_DialogueSubsystem::TypingTick()
{
	if (bSkipRequested || TypingIndex >= FullDialogueString.Len())
	{
		EndTyping();
		return;
	}

	CurrentDialogueString.AppendChar(FullDialogueString[TypingIndex]);
	++TypingIndex;

	OnUpdateDialogue.Broadcast(FText::FromString(CurrentDialogueString));
}

void UDLG_DialogueSubsystem::EndTyping()
{
	if (TypingTimerHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(TypingTimerHandle);
	}

	CurrentDialogueString = FullDialogueString;
	OnUpdateDialogue.Broadcast(FText::FromString(CurrentDialogueString));

	DialogueState = EDialogueState::TypingEnd;
}
