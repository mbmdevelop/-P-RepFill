#include "UI/UserWidgets/RFRematchVotingUserWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void URFRematchVotingUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	AcceptButton->OnClicked.AddUniqueDynamic(this, &URFRematchVotingUserWidget::OnAcceptButtonClicked);
	DenyButton->OnClicked.AddUniqueDynamic(this, &URFRematchVotingUserWidget::OnDenyButtonClicked);
}

void URFRematchVotingUserWidget::OnAcceptButtonClicked()
{
	OnRematchVotingDelegate.Broadcast(true);
}

void URFRematchVotingUserWidget::OnDenyButtonClicked()
{
	OnRematchVotingDelegate.Broadcast(false);
}