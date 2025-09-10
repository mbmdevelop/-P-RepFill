#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OnlineSessionSettings.h"
#include "RFMainMenuOnlineOptsUserWidget.generated.h"

class UButton;
class UCheckBox;
class UEditableTextBox;
class UHorizontalBox;
class UScrollBox;
class UVerticalBox;

class URFMainMenuSessionInfoUserWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnOnlineOptsConfirmedSignature, uint8, NumPlayers, bool, HostOnLan);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFindSessionsRequestedSignature, bool, FindLanSessions);

DECLARE_MULTICAST_DELEGATE_OneParam(FOnJoinSessionRequestedSignature, const FOnlineSessionSearchResult& OnlineSessionData);

UCLASS()
class REPFILL_API URFMainMenuOnlineOptsUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void PopulateFindSessionsResultsBox(const TArray<FOnlineSessionSearchResult>& SearchSessionResults);
	
	UPROPERTY(EditDefaultsOnly, Category="Parameters")
	TSubclassOf<UUserWidget> SessionInfoUserWidgetClass;

	FOnOnlineOptsConfirmedSignature OnOnlineOptsConfirmedDelegate;
	
	FOnFindSessionsRequestedSignature OnFindSessionsRequestedDelegate;

	FOnJoinSessionRequestedSignature OnJoinSessionRequestedDelegate;

protected:
	//Begin UUserWidget
	void NativeConstruct() override;
	//End UUserWidget

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UHorizontalBox* RootBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UVerticalBox* OnlineSessionOptsBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UEditableTextBox* NumPlayersSelectionBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UCheckBox* HostOnLanCheckBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UButton* CreateSessionButton;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UVerticalBox* FindSessionsBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UButton* FindSessionsButton;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UCheckBox* FindLanSessionsCheckBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UScrollBox* FindSessionsResultsBox;

private:
	void CleanFindSessionsResultsBox();

	UFUNCTION()
	void OnCreateSessionButtonClicked();

	UFUNCTION()
	void OnFindSessionsButtonClicked();

	UFUNCTION()
	void OnJoinSessionButtonClicked(URFMainMenuSessionInfoUserWidget* InstigatorSessionInfoWidget);

	TArray<URFMainMenuSessionInfoUserWidget*> SessionInfoWidgets;
};
