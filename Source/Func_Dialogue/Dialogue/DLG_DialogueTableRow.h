#pragma once

#include "CoreMinimal.h"

#include "Engine\DataTable.h"

#include "DLG_DialogueTableRow.generated.h"

USTRUCT(BlueprintType)
struct FDialogueTableRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	int32 Index;

	UPROPERTY(EditAnywhere)
	FText Speaker;

	UPROPERTY(EditAnywhere)
	FText Dialogue;
};