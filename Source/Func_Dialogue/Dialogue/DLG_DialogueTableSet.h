// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DLG_DialogueTableSet.generated.h"

UCLASS()
class FUNC_DIALOGUE_API UDLG_DialogueTableSet : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere)
	float TypingInterval;

	UPROPERTY(EditAnywhere)
	float TypingSkipDelay;

	UPROPERTY(EditAnywhere)
	TMap<FName, UDataTable*> DialogueTables;
};
