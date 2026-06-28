// Fill out your copyright notice in the Description page of Project Settings.


#include "DLG_DialogueWidget.h"

#include "Components\TextBlock.h"

void UDLG_DialogueWidget::SetSpeakerText(const FText& Speaker)
{
	if (SpeakerText)
	{
		SpeakerText->SetText(Speaker);
	}
}

void UDLG_DialogueWidget::SetDialogueText(const FText& Dialogue)
{
	if (DialogueText)
	{
		DialogueText->SetText(Dialogue);
	}
}
