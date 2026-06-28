// Fill out your copyright notice in the Description page of Project Settings.


#include "DLG_DialogueProvider.h"

#include "DLG_DialogueSubsystem.h"

void ADLG_DialogueProvider::Interact()
{
	Super::Interact();

	if (UDLG_DialogueSubsystem* Subsystem = GetGameInstance()->GetSubsystem<UDLG_DialogueSubsystem>())
	{
		Subsystem->EnterDialogueMode(DialogueID);
	}
}
