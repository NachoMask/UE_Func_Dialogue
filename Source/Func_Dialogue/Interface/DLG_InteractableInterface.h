// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DLG_InteractableInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UDLG_InteractableInterface : public UInterface
{
	GENERATED_BODY()
};

class FUNC_DIALOGUE_API IDLG_InteractableInterface
{
	GENERATED_BODY()

public:
	virtual void ShowOutline() = 0;
	virtual void HideOutline() = 0;
	virtual void Interact() = 0;
};
