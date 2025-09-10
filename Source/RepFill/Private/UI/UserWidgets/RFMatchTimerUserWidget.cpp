#include "UI/UserWidgets/RFMatchTimerUserWidget.h"

#include "Components/TextBlock.h"
#include "Kismet/KismetStringLibrary.h"

#include "Core/GameStates/RFGameState.h"

void URFMatchTimerUserWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	ARFGameState* RFGameState = GetWorld()->GetGameState<ARFGameState>();
	if (IsValid(RFGameState))
	{
		FString FormatString = UKismetStringLibrary::TimeSecondsToString(RFGameState->GetBestMatchTimeSeconds());
		BestMatchTimeText->SetText(FText::FromString(FormatString));

		FormatString = UKismetStringLibrary::TimeSecondsToString(RFGameState->GetServerMatchTimeSeconds());
		CurrentMatchTimeText->SetText(FText::FromString(FormatString));
	}
}