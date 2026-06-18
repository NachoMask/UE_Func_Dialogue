// Fill out your copyright notice in the Description page of Project Settings.


#include "DLG_InteractableActor.h"

// Sets default values
ADLG_InteractableActor::ADLG_InteractableActor()
{
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	// Mesh->SetupAttachment(RootComponent);
	SetRootComponent(Mesh);
}

void ADLG_InteractableActor::ShowOutline()
{
	if (Mesh)
	{
		Mesh->SetRenderCustomDepth(true);
	}
}

void ADLG_InteractableActor::HideOutline()
{
	if (Mesh)
	{
		Mesh->SetRenderCustomDepth(false);
	}
}

void ADLG_InteractableActor::Interact()
{
	GEngine->AddOnScreenDebugMessage(-1, 0.5f, FColor::Green, TEXT("Interact"));
}