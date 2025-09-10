#include "UI/UserWidgets/RFQuitButtonUserWidget.h"
#include "Components/Button.h"

void URFQuitButtonUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	QuitButton->OnClicked.AddUniqueDynamic(this, &URFQuitButtonUserWidget::OnQuitButtonClicked);
}

void URFQuitButtonUserWidget::OnQuitButtonClicked()
{
	OnQuitRequestedDelegate.Broadcast();
}