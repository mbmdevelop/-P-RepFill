#include "UI/HUD/RFMainMenuHUD.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

#include "Core/Subsystems/RFOnlineSessionSubsystem.h"
#include "UI/UserWidgets/RFMainMenuLocalOptsUserWidget.h"
#include "UI/UserWidgets/RFMainMenuMultiplayerOptsUserWidget.h"
#include "UI/UserWidgets/RFMainMenuOnlineOptsUserWidget.h"

#include "Core/RepFillLog.h"

void ARFMainMenuHUD::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	const UWorld* World = GetWorld();
	if (!IsValid(World) || !World->IsGameWorld())
	{
		return;
	}

	UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(GetWorld());
	RFOnlineSessionSubsystem = IsValid(GameInstance) ? GameInstance->GetSubsystem<URFOnlineSessionSubsystem>() : nullptr;
	if(IsValid(RFOnlineSessionSubsystem))
	{
		RFOnlineSessionSubsystem->RFOnFindSessionsCompleteDelegate.AddUObject(this, &ARFMainMenuHUD::OnFindSessionsComplete);
	}

	SetupUserWidgets();
}

void ARFMainMenuHUD::SetupUserWidgets()
{
	GameTitleUserWidget->AddToViewport();

	MultiplayerOptsUserWidget->AddToViewport();
	MultiplayerOptsUserWidget->LocalMultiButton->OnClicked.AddUniqueDynamic(this, &ARFMainMenuHUD::OnLocalMultiButtonClicked);
	MultiplayerOptsUserWidget->OnlineMultiButton->OnClicked.AddUniqueDynamic(this, &ARFMainMenuHUD::OnOnlineMultiButtonClicked);
	MultiplayerOptsUserWidget->QuitButton->OnClicked.AddUniqueDynamic(this, &ARFMainMenuHUD::OnQuitButtonClicked);

	LocalOptsUserWidget->AddToViewport();
	LocalOptsUserWidget->OnLocalOptsConfirmedDelegate.AddUniqueDynamic(this, &ARFMainMenuHUD::OnLocalOptsConfirmed);
	SetUserWidgetEnable(LocalOptsUserWidget, false);

	OnlineOptsUserWidget->AddToViewport();
	OnlineOptsUserWidget->OnOnlineOptsConfirmedDelegate.AddUniqueDynamic(this, &ARFMainMenuHUD::OnOnlineOptsConfirmed);
	OnlineOptsUserWidget->OnFindSessionsRequestedDelegate.AddUniqueDynamic(this, &ARFMainMenuHUD::OnFindSessionsRequested);
	OnlineOptsUserWidget->OnJoinSessionRequestedDelegate.AddUObject(this, &ARFMainMenuHUD::OnJoinSessionRequested);
	SetUserWidgetEnable(OnlineOptsUserWidget, false);
}

void ARFMainMenuHUD::SetUserWidgetEnable(UUserWidget* UserWidget, bool NewValue)
{
	if (!IsValid(UserWidget))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid UserWidget(UUserWidget)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	ESlateVisibility NewVisibility = NewValue ? ESlateVisibility::Visible : ESlateVisibility::Collapsed;
	UserWidget->SetVisibility(NewVisibility);

	UserWidget->SetIsEnabled(NewValue);
}

void ARFMainMenuHUD::OnLocalMultiButtonClicked()
{
	SetUserWidgetEnable(MultiplayerOptsUserWidget, false);
	SetUserWidgetEnable(LocalOptsUserWidget, true);
}

void ARFMainMenuHUD::OnOnlineMultiButtonClicked()
{
	SetUserWidgetEnable(MultiplayerOptsUserWidget, false);
	SetUserWidgetEnable(OnlineOptsUserWidget, true);
}

void ARFMainMenuHUD::OnQuitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, true);
}

void ARFMainMenuHUD::OnLocalOptsConfirmed(uint8 NumPlayers)
{
	UGameplayStatics::OpenLevel(GetWorld(), "L_MatchMap_P", true, FString("MaxPlayers=" + FString::FromInt(NumPlayers)));
}

void ARFMainMenuHUD::OnOnlineOptsConfirmed(uint8 NumPlayers, bool HostOnLan)
{
	if (!IsValid(RFOnlineSessionSubsystem))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid RFOnlineSessionSubsystem(URFOnlineSessionSubsystem)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	RFOnlineSessionSubsystem->CreateSession(NumPlayers, HostOnLan);
}

void ARFMainMenuHUD::OnFindSessionsRequested(bool FindLanSessions)
{
	if (!IsValid(RFOnlineSessionSubsystem))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid RFOnlineSessionSubsystem(URFOnlineSessionSubsystem)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	RFOnlineSessionSubsystem->FindSessions(10, FindLanSessions);
}

void ARFMainMenuHUD::OnFindSessionsComplete(const TArray<FOnlineSessionSearchResult>& SessionResults, bool Successful)
{
	OnlineOptsUserWidget->PopulateFindSessionsResultsBox(SessionResults);
}

void ARFMainMenuHUD::OnJoinSessionRequested(const FOnlineSessionSearchResult& OnlineSessionData)
{
	if (!IsValid(RFOnlineSessionSubsystem))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid RFOnlineSessionSubsystem(URFOnlineSessionSubsystem)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	RFOnlineSessionSubsystem->JoinGameSession(OnlineSessionData);
}