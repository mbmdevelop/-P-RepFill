#include "UI/UserWidgets/RFMatchWinnerMessageUserWidget.h"

#include "Components/TextBlock.h"
#include "Core/GameStates/RFGameState.h"

#include "Core/RepFillLog.h"

void URFMatchWinnerMessageUserWidget::PlayDisplayAnim_Implementation()
{
	Super::NativeConstruct();
	
	ARFGameState* RFGameState = GetWorld()->GetGameState<ARFGameState>();
	if (!IsValid(RFGameState))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid RFGameState(ARFGameState)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	const FLinearColor& MatchWinnerColor = RFGameState->GetMatchWinnerColor();

	const FString PlayerTextStr = GetColorNameFromLinearColor(MatchWinnerColor) + " Player";
	PlayerText->SetText(FText::FromString(PlayerTextStr));
	PlayerText->SetColorAndOpacity(MatchWinnerColor);

	MessageText->SetColorAndOpacity(MatchWinnerColor);
}

const FString URFMatchWinnerMessageUserWidget::GetColorNameFromLinearColor(const FLinearColor& Color) const
{
	if (Color == FLinearColor::Red) return "Red";
	if (Color == FLinearColor::Blue) return "Blue";
	if (Color == FLinearColor::Green) return "Green";
	if (Color == FLinearColor::Yellow) return "Yellow";
	
	return "Black";
}