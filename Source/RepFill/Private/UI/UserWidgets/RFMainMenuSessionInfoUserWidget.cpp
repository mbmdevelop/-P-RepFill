#include "UI/UserWidgets/RFMainMenuSessionInfoUserWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void URFMainMenuSessionInfoUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	JoinSessionButton->OnClicked.AddUniqueDynamic(this, &URFMainMenuSessionInfoUserWidget::OnJoinSessionButtonClicked);
}

void URFMainMenuSessionInfoUserWidget::Initialize(const FOnlineSessionSearchResult& SearchSessionResult)
{
	ServerNameText->SetText(FText::FromString(SearchSessionResult.Session.OwningUserName));
	
	const int32 NumMaxPlayers = SearchSessionResult.Session.SessionSettings.NumPublicConnections;
	const int32 NumCurrentPlayers = NumMaxPlayers - SearchSessionResult.Session.NumOpenPublicConnections;
	const FString& NumPlayersStr = FString::FromInt(NumCurrentPlayers) + "/" + FString::FromInt(NumMaxPlayers);
	NumPlayersText->SetText(FText::FromString(NumPlayersStr));

	PingText->SetText(FText::FromString(FString::FromInt(SearchSessionResult.PingInMs)));

	OnlineSessionData = SearchSessionResult;
}

const FOnlineSessionSearchResult& URFMainMenuSessionInfoUserWidget::GetOnlineSessionData() const
{
	return OnlineSessionData;
}

void URFMainMenuSessionInfoUserWidget::OnJoinSessionButtonClicked()
{
	OnJoinSessionButtonClickedDelegate.Broadcast(this);
}