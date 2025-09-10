#include "UI/HUD/RFMatchHUD.h"

#include "Blueprint/UserWidget.h"
#include "Engine/Canvas.h"
#include "Kismet/GameplayStatics.h"

#include "Characters/RFCharacter.h"
#include "Core/RepFillLog.h"
#include "Core/GameModes/RFMatchGameMode.h"
#include "Core/GameViewports/RFGameViewportClient.h"
#include "UI/UserWidgets/RFBestMatchTimeMessageUserWidget.h"
#include "UI/UserWidgets/RFEndMatchMessageUserWidget.h"
#include "UI/UserWidgets/RFMatchTimerUserWidget.h"
#include "UI/UserWidgets/RFMatchWinnerMessageUserWidget.h"
#include "UI/UserWidgets/RFQuitButtonUserWidget.h"
#include "UI/UserWidgets/RFRematchVotingUserWidget.h"
#include "UI/UserWidgets/RFStartMatchCountdownUserWidget.h"

ARFMatchHUD::ARFMatchHUD()
{
	MatchTimerUserWiget = nullptr;

	QuitButtonUserWiget = nullptr;

	StartMatchCountdownUserWidget = nullptr;

	EndMatchMessageUserWidget = nullptr;
	
	BestMatchTimeMessageUserWidget = nullptr;

	MatchWinnerMessageUserWidget = nullptr;

	RematchVotingUserWidget = nullptr;

	WaitingPlayersVotingTextUserWiget = nullptr;

	StartMatchCountdownTime = 0;

	ShowQuitButtonCountdownTime = 0.0f;

	PlayerColorBarHeight = 8.0f;
}

void ARFMatchHUD::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	const UWorld* World = GetWorld();
	if (!IsValid(World) || !World->IsGameWorld())
	{
		return;
	}

	SetupUserWidgets();
}

void ARFMatchHUD::DrawHUD()
{
	Super::DrawHUD();

	Cosm_DrawColorBars();
}

void ARFMatchHUD::HandlePreMatchWaitingForPlayers()
{
	SetUserWidgetEnable(WaitingPlayersVotingTextUserWiget, false);

	FTimerManager& TimerMngr = GetWorld()->GetTimerManager();
	TimerMngr.SetTimer(ShowQuitButtonTimerHandle, this, &ARFMatchHUD::OnShowQuitButtonTimerFinished, ShowQuitButtonCountdownTime, false);
}

void ARFMatchHUD::HandlePreMatchDisplayingControls()
{
	FTimerManager& TimerMngr = GetWorld()->GetTimerManager();
	TimerMngr.ClearTimer(ShowQuitButtonTimerHandle);

	SetUserWidgetEnable(WaitingPlayersVotingTextUserWiget, false);
	SetUserWidgetEnable(QuitButtonUserWiget, false);
}

void ARFMatchHUD::HandlePreMatchWaitingForStartCountdown()
{
	SetUserWidgetEnable(WaitingPlayersVotingTextUserWiget, false);
	SetUserWidgetEnable(StartMatchCountdownUserWidget, true);

	StartMatchCountdownUserWidget->PlayCountDownAnim(StartMatchCountdownTime);
}

void ARFMatchHUD::HandleMatchHasStarted()
{
	SetUserWidgetEnable(StartMatchCountdownUserWidget, false);
}

void ARFMatchHUD::HandlePostMatchWaitingForEndCountdown()
{
	SetUserWidgetEnable(EndMatchMessageUserWidget, true);

	EndMatchMessageUserWidget->PlayDisplayAnim();
}

void ARFMatchHUD::HandlePostMatchDisplayingBestMatchTime()
{
	SetUserWidgetEnable(EndMatchMessageUserWidget, false);
	SetUserWidgetEnable(BestMatchTimeMessageUserWidget, true);

	BestMatchTimeMessageUserWidget->PlayDisplayAnim();
}

void ARFMatchHUD::HandlePostMatchDisplayingMatchWinner()
{
	SetUserWidgetEnable(EndMatchMessageUserWidget, false);
	SetUserWidgetEnable(BestMatchTimeMessageUserWidget, false);
	SetUserWidgetEnable(MatchWinnerMessageUserWidget, true);

	MatchWinnerMessageUserWidget->PlayDisplayAnim();
}

void ARFMatchHUD::HandlePostMatchWaitingRematchVoting()
{
	SetUserWidgetEnable(MatchWinnerMessageUserWidget, false);
	SetUserWidgetEnable(RematchVotingUserWidget, true);
}

void ARFMatchHUD::SetupUserWidgets()
{
	MatchTimerUserWiget->AddToViewport();

	QuitButtonUserWiget->AddToViewport();
	QuitButtonUserWiget->OnQuitRequestedDelegate.AddUniqueDynamic(this, &ARFMatchHUD::OnQuitRequested);
	SetUserWidgetEnable(QuitButtonUserWiget, false);

	StartMatchCountdownUserWidget->AddToViewport();
	SetUserWidgetEnable(StartMatchCountdownUserWidget, false);

	EndMatchMessageUserWidget->AddToViewport();
	SetUserWidgetEnable(EndMatchMessageUserWidget, false);

	BestMatchTimeMessageUserWidget->AddToViewport();
	SetUserWidgetEnable(BestMatchTimeMessageUserWidget, false);

	MatchWinnerMessageUserWidget->AddToViewport();
	SetUserWidgetEnable(MatchWinnerMessageUserWidget, false);

	RematchVotingUserWidget->AddToViewport();
	RematchVotingUserWidget->OnRematchVotingDelegate.AddUniqueDynamic(this, &ARFMatchHUD::OnRematchVoting);
	SetUserWidgetEnable(RematchVotingUserWidget, false);

	WaitingPlayersVotingTextUserWiget->AddToViewport();
	SetUserWidgetEnable(WaitingPlayersVotingTextUserWiget, false);
}

void ARFMatchHUD::SetUserWidgetEnable(UUserWidget* UserWidget, bool NewValue)
{
	if (!IsValid(UserWidget))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid UserWidget(UUserWidget)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	UserWidget->SetIsEnabled(NewValue);

	ESlateVisibility NewVisibility = NewValue ? ESlateVisibility::Visible : ESlateVisibility::Collapsed;
	UserWidget->SetVisibility(NewVisibility);
}

void ARFMatchHUD::Cosm_DrawColorBars()
{
	if (GetNetMode() == ENetMode::NM_Standalone)
	{
		return;
	}

	if (!IsValid(Canvas))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid Canvas(UCanvas)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	const ARFCharacter* RFCharacter = Cast<ARFCharacter>(GetOwningPawn());
	if (!IsValid(RFCharacter))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid RFCharacter(ARFCharacter)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	DrawRect(RFCharacter->GetCharacterColor(), 0.0f, 0.0f, Canvas->SizeX, PlayerColorBarHeight);
	DrawRect(RFCharacter->GetCharacterColor(), 0.0f, Canvas->SizeY - PlayerColorBarHeight, Canvas->SizeX, PlayerColorBarHeight);
}

void ARFMatchHUD::OnShowQuitButtonTimerFinished()
{
	SetUserWidgetEnable(QuitButtonUserWiget, true);
}

void ARFMatchHUD::OnQuitRequested()
{
	UGameplayStatics::OpenLevel(GetWorld(), "L_MainMenuMap_P", true, "Closed");
}

void ARFMatchHUD::OnRematchVoting(bool RematchVotingResult)
{
	SetUserWidgetEnable(RematchVotingUserWidget, false);
	SetUserWidgetEnable(WaitingPlayersVotingTextUserWiget, true);

	OnStoreRematchVotingRequestedDelegate.Broadcast(RematchVotingResult);
}