#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OnlineSessionSettings.h"
#include "RFMainMenuSessionInfoUserWidget.generated.h"

class UButton;
class UHorizontalBox;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnJoinSessionButtonClickedSignature, URFMainMenuSessionInfoUserWidget*, SessionInfoWidget);

UCLASS()
class REPFILL_API URFMainMenuSessionInfoUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void Initialize(const FOnlineSessionSearchResult& SearchSessionResult);

	const FOnlineSessionSearchResult& GetOnlineSessionData() const;

	FOnJoinSessionButtonClickedSignature OnJoinSessionButtonClickedDelegate;

protected:
	//Begin UUserWidget
	void NativeConstruct() override;
	//End UUserWidget

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UHorizontalBox* RootBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UTextBlock* ServerNameText;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UTextBlock* NumPlayersText;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UTextBlock* PingText;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UButton* JoinSessionButton;

private:
	UFUNCTION()
	void OnJoinSessionButtonClicked();

	FOnlineSessionSearchResult OnlineSessionData;
};
