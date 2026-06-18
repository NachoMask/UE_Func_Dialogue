// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "Interface\DLG_InteractableInterface.h"

#include "DLG_InteractableActor.generated.h"

UCLASS()
class FUNC_DIALOGUE_API ADLG_InteractableActor : public AActor, public IDLG_InteractableInterface
{
	GENERATED_BODY()
	
public:	
	ADLG_InteractableActor();

public:
	virtual void ShowOutline() override;
	virtual void HideOutline() override;
	virtual void Interact() override;

protected:
	UPROPERTY(VisibleAnywhere, Category = "DLG|Mesh")
	TObjectPtr<UStaticMeshComponent> Mesh;
};
