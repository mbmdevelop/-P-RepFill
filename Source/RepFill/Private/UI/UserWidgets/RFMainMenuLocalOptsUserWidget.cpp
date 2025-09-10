#include "UI/UserWidgets/RFMainMenuLocalOptsUserWidget.h"

#include "Components/Button.h"
#include "Components/EditableTextBox.h"

void URFMainMenuLocalOptsUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ConfirmButton->OnClicked.AddUniqueDynamic(this, &URFMainMenuLocalOptsUserWidget::OnConfirmButtonClicked);
}

void URFMainMenuLocalOptsUserWidget::OnConfirmButtonClicked()
{
	const uint8 NumPlayers = FCString::Atoi(*NumPlayersSelectionBox->GetText().ToString());
	OnLocalOptsConfirmedDelegate.Broadcast(NumPlayers);
}