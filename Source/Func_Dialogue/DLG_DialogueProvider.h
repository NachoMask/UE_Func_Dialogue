// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DLG_InteractableActor.h"

#include "Interface\DLG_DialogueProvideInterface.h"

#include "DLG_DialogueProvider.generated.h"

UCLASS()
class FUNC_DIALOGUE_API ADLG_DialogueProvider : public ADLG_InteractableActor, public IDLG_DialogueProvideInterface
{
	GENERATED_BODY()
	
public:
	void Interact() override;

protected:
	UPROPERTY(EditAnywhere, Category = "DLG|Dialogue")
	FName DialogueID;
};
