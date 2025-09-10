#include "UI/UserWidgets/RFStartMatchCountdownUserWidget.h"
#include "Components/TextBlock.h"

void URFStartMatchCountdownUserWidget::PlayCountDownAnim_Implementation(uint8 InCountdownTime)
{
	CountdownTime = InCountdownTime;
	CurrentCountdownTime = CountdownTime - 1;

	CountdownText->SetText(FText::AsNumber(CurrentCountdownTime));
}