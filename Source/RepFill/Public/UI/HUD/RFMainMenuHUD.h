#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "OnlineSessionSettings.h"
#include "RFMainMenuHUD.generated.h"

class URFMainMenuLocalOptsUserWidget;
class URFMainMenuMultiplayerOptsUserWidget;
class URFMainMenuOnlineOptsUserWidget;
class URFOnlineSessionSubsystem;

UCLASS(Abstract)
class REPFILL_API ARFMainMenuHUD : public AHUD
{
	GENERATED_BODY()

public:
	//Begin AHUD
	void PostInitializeComponents() override;
	//End AHUD

private:
	void SetupUserWidgets();

	void SetUserWidgetEnable(UUserWidget* UserWidget, bool NewValue);

	UFUNCTION()
	void OnLocalMultiButtonClicked();

	UFUNCTION()
	void OnOnlineMultiButtonClicked();

	UFUNCTION()
	void OnQuitButtonClicked();

	UFUNCTION()
	void OnLocalOptsConfirmed(uint8 NumPlayers);

	UFUNCTION()
	void OnOnlineOptsConfirmed(uint8 NumPlayers, bool HostOnLan);

	UFUNCTION()
	void OnFindSessionsRequested(bool FindLanSessions);

	void OnFindSessionsComplete(const TArray<FOnlineSessionSearchResult>& SessionResults, bool Successful);

	void OnJoinSessionRequested(const FOnlineSessionSearchResult& OnlineSessionData);

	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta = (AllowPrivateAccess = true))
	TObjectPtr<UUserWidget> GameTitleUserWidget;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta = (AllowPrivateAccess = true))
	TObjectPtr<URFMainMenuMultiplayerOptsUserWidget> MultiplayerOptsUserWidget;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta = (AllowPrivateAccess = true))
	TObjectPtr<URFMainMenuLocalOptsUserWidget> LocalOptsUserWidget;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|UserWidgets", meta = (AllowPrivateAccess = true))
	TObjectPtr<URFMainMenuOnlineOptsUserWidget> OnlineOptsUserWidget;

	URFOnlineSessionSubsystem* RFOnlineSessionSubsystem;
};
