#include "UI/UserWidgets/RFBestMatchTimeMessageUserWidget.h"

#include "Components/TextBlock.h"
#include "Kismet/KismetStringLibrary.h"

#include "Core/GameStates/RFGameState.h"

void URFBestMatchTimeMessageUserWidget::PlayDisplayAnim_Implementation()
{
	ARFGameState* RFGameState = GetWorld()->GetGameState<ARFGameState>();
	if (IsValid(RFGameState))
	{
		FString FormatString = UKismetStringLibrary::TimeSecondsToString(RFGameState->GetBestMatchTimeSeconds());
		BestMatchTimeText->SetText(FText::FromString(FormatString));
	}
}