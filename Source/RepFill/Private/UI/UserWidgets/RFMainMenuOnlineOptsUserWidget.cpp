#include "UI/UserWidgets/RFMainMenuOnlineOptsUserWidget.h"

#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/EditableTextBox.h"
#include "Components/ScrollBox.h"

#include "UI/UserWidgets/RFMainMenuSessionInfoUserWidget.h"

void URFMainMenuOnlineOptsUserWidget::PopulateFindSessionsResultsBox(const TArray<FOnlineSessionSearchResult>& SearchSessionResults)
{
	for (const FOnlineSessionSearchResult& SearchSessionResult : SearchSessionResults)
	{
		URFMainMenuSessionInfoUserWidget* NewSessionInfoWidget = CreateWidget<URFMainMenuSessionInfoUserWidget>(this, SessionInfoUserWidgetClass);
		if(!IsValid(NewSessionInfoWidget))
		{
			continue;
		}

		NewSessionInfoWidget->Initialize(SearchSessionResult);
		NewSessionInfoWidget->OnJoinSessionButtonClickedDelegate.AddUniqueDynamic(this, &URFMainMenuOnlineOptsUserWidget::OnJoinSessionButtonClicked);

		FindSessionsResultsBox->AddChild(NewSessionInfoWidget);
		SessionInfoWidgets.AddUnique(NewSessionInfoWidget);
	}
}

void URFMainMenuOnlineOptsUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SessionInfoWidgets.Empty();

	//TODO: Set both Checkbox to "true" for debugging. Delete this later
	HostOnLanCheckBox->SetIsChecked(true);
	FindLanSessionsCheckBox->SetIsChecked(true);

	CreateSessionButton->OnClicked.AddUniqueDynamic(this, &URFMainMenuOnlineOptsUserWidget::OnCreateSessionButtonClicked);
	FindSessionsButton->OnClicked.AddUniqueDynamic(this, &URFMainMenuOnlineOptsUserWidget::OnFindSessionsButtonClicked);
}

void URFMainMenuOnlineOptsUserWidget::CleanFindSessionsResultsBox()
{
	FindSessionsResultsBox->ClearChildren();

	for (URFMainMenuSessionInfoUserWidget* SessionInfoWidget : SessionInfoWidgets)
	{
		if (!IsValid(SessionInfoWidget))
		{
			continue;
		}

		SessionInfoWidget->OnJoinSessionButtonClickedDelegate.RemoveDynamic(this, &URFMainMenuOnlineOptsUserWidget::OnJoinSessionButtonClicked);
		SessionInfoWidget->MarkAsGarbage();
		SessionInfoWidget = nullptr;
	}
	
	SessionInfoWidgets.Empty();
}

void URFMainMenuOnlineOptsUserWidget::OnCreateSessionButtonClicked()
{
	const uint8 NumPlayers = FCString::Atoi(*NumPlayersSelectionBox->GetText().ToString());
	OnOnlineOptsConfirmedDelegate.Broadcast(NumPlayers, HostOnLanCheckBox->IsChecked());
}

void URFMainMenuOnlineOptsUserWidget::OnFindSessionsButtonClicked()
{
	CleanFindSessionsResultsBox();

	OnFindSessionsRequestedDelegate.Broadcast(FindLanSessionsCheckBox->IsChecked());
}

void URFMainMenuOnlineOptsUserWidget::OnJoinSessionButtonClicked(URFMainMenuSessionInfoUserWidget* InstigatorSessionInfoWidget)
{
	if (!IsValid(InstigatorSessionInfoWidget))
	{
		return;
	}

	OnJoinSessionRequestedDelegate.Broadcast(InstigatorSessionInfoWidget->GetOnlineSessionData());
}