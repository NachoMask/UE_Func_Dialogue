// Fill out your copyright notice in the Description page of Project Settings.


#include "DLG_PlayerController.h"

#include "DLG_Character.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "DLG_DialogueWidget.h"
#include "DLG_DialogueSubsystem.h"

void ADLG_PlayerController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);

	PossessedCharacter = Cast<ADLG_Character>(aPawn);
	
	SetupInputs(MoveIMC);
}

void ADLG_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);

	if (EnhancedInputComponent)
	{
		EnhancedInputComponent->ClearActionBindings();

		BindActions(MoveIMC);
		BindActions(DialogueIMC);
	}
}

void ADLG_PlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (DialogueWidgetClass)
	{
		DialogueWidget = CreateWidget<UDLG_DialogueWidget>(this, DialogueWidgetClass);
		if (DialogueWidget)
		{
			DialogueWidget->AddToViewport(0);
			DialogueWidget->SetVisibility(ESlateVisibility::Hidden);
		}
	}

	if (UDLG_DialogueSubsystem* Subsystem = GetGameInstance()->GetSubsystem<UDLG_DialogueSubsystem>())
	{
		Subsystem->RegisterPlayerController(this);

		if (DialogueWidget)
		{
			Subsystem->OnUpdateSpeaker.AddUObject(DialogueWidget, &UDLG_DialogueWidget::SetSpeakerText);
			Subsystem->OnUpdateDialogue.AddUObject(DialogueWidget, &UDLG_DialogueWidget::SetDialogueText);
		}
	}
}

void ADLG_PlayerController::EnterDialogueInputMode()
{
	if (DialogueWidget && DialogueWidget->GetVisibility() != ESlateVisibility::Visible)
	{
		DialogueWidget->SetVisibility(ESlateVisibility::Visible);
	}

	SetupInputs(DialogueIMC);
}

void ADLG_PlayerController::ExitDialogueInputMode()
{
	if (DialogueWidget && DialogueWidget->GetVisibility() != ESlateVisibility::Hidden)
	{
		DialogueWidget->SetVisibility(ESlateVisibility::Hidden);
	}

	SetupInputs(MoveIMC);
}

void ADLG_PlayerController::BindActions(UInputMappingContext* Context)
{
	check(Context);

	const TArray<FEnhancedActionKeyMapping>& Mappings = Context->GetMappings();

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (EnhancedInputComponent)
	{
		TSet<const UInputAction*> UniqueActions;

		for (const FEnhancedActionKeyMapping& Mapping : Mappings)
		{
			UniqueActions.Add(Mapping.Action);
		}

		for (const UInputAction* Action : UniqueActions)
		{
			EnhancedInputComponent->BindAction(Action,
				ETriggerEvent::Triggered,
				Cast<UObject>(this), Action->GetFName());
		}
	}
}

void ADLG_PlayerController::SetupInputs(UInputMappingContext* Context)
{
	check(Context);

	UEnhancedInputLocalPlayerSubsystem* Subsystem
		= ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	if (Subsystem)
	{
		Subsystem->ClearAllMappings();

		FModifyContextOptions Option;
		Option.bForceImmediately = 1;

		Subsystem->AddMappingContext(Context, 0, Option);
	}
}

void ADLG_PlayerController::MoveAction(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		PossessedCharacter->MoveAction(Value.Get<FVector2D>());
	}
}

void ADLG_PlayerController::CameraAction(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		PossessedCharacter->CameraAction(Value.Get<FVector2D>());
	}
}

void ADLG_PlayerController::InteractAction(const FInputActionValue& Value)
{
	if (PossessedCharacter)
	{
		PossessedCharacter->InteractAction();
	}
}

void ADLG_PlayerController::ProgressDialogueAction(const FInputActionValue& Value)
{
	if (UDLG_DialogueSubsystem* Subsystem = GetGameInstance()->GetSubsystem<UDLG_DialogueSubsystem>())
	{
		Subsystem->ProgressDialogue();
	}
}
