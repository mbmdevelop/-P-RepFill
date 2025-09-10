#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RFMatchHUD.generated.h"

class URFBestMatchTimeMessageUserWidget;
class URFEndMatchMessageUserWidget;
class URFMatchTimerUserWidget;
class URFMatchWinnerMessageUserWidget;
class URFQuitButtonUserWidget;
class URFRematchVotingUserWidget;
class URFStartMatchCountdownUserWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStoreRematchVotingRequestedSignature, bool, VotingResult);

UCLASS(Abstract)
class REPFILL_API ARFMatchHUD : public AHUD
{
	GENERATED_BODY()

public:
	ARFMatchHUD();

	//Begin AHUD
	void PostInitializeComponents() override;

	void DrawHUD() override;
	//End AHUD

	void HandlePreMatchWaitingForPlayers();
	void HandlePreMatchDisplayingControls();
	void HandlePreMatchWaitingForStartCountdown();
	void HandleMatchHasStarted();
	void HandlePostMatchWaitingForEndCountdown();
	void HandlePostMatchDisplayingBestMatchTime();
	void HandlePostMatchDisplayingMatchWinner();
	void HandlePostMatchWaitingRematchVoting();

	FOnStoreRematchVotingRequestedSignature OnStoreRematchVotingRequestedDelegate;

private:
	void SetupUserWidgets();

	void SetUserWidgetEnable(UUserWidget* UserWidget, bool NewValue);

	void Cosm_DrawColorBars();

	UFUNCTION()
	void OnShowQuitButtonTimerFinished();

	UFUNCTION()
	void OnQuitRequested();

	UFUNCTION()
	void OnRematchVoting(bool RematchVotingResult);

	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta=(AllowPrivateAccess=true))
	TObjectPtr<URFMatchTimerUserWidget> MatchTimerUserWiget;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta=(AllowPrivateAccess=true))
	TObjectPtr<URFQuitButtonUserWidget> QuitButtonUserWiget;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta=(AllowPrivateAccess=true))
	TObjectPtr<URFStartMatchCountdownUserWidget> StartMatchCountdownUserWidget;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta=(AllowPrivateAccess=true))
	TObjectPtr<URFEndMatchMessageUserWidget> EndMatchMessageUserWidget;
	
	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta=(AllowPrivateAccess=true))
	TObjectPtr<URFBestMatchTimeMessageUserWidget> BestMatchTimeMessageUserWidget;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta=(AllowPrivateAccess=true))
	TObjectPtr<URFMatchWinnerMessageUserWidget> MatchWinnerMessageUserWidget;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta=(AllowPrivateAccess=true))
	TObjectPtr<URFRematchVotingUserWidget> RematchVotingUserWidget;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta=(AllowPrivateAccess=true))
	TObjectPtr<UUserWidget> WaitingPlayersVotingTextUserWiget;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|Timers", meta=(AllowPrivateAccess=true))
	uint8 StartMatchCountdownTime;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|Timers", meta=(AllowPrivateAccess=true))
	float ShowQuitButtonCountdownTime;

	UPROPERTY(EditDefaultsOnly, Category="Parameters", meta=(AllowPrivateAccess=true))
	float PlayerColorBarHeight;

	FTimerHandle ShowQuitButtonTimerHandle;
};