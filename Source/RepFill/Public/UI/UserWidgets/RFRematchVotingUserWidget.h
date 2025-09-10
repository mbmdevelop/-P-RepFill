#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RFRematchVotingUserWidget.generated.h"

class UButton;
class UHorizontalBox;
class UTextBlock;
class UVerticalBox;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRematchVotingSignature, bool, VotingResult);

UCLASS(Abstract)
class REPFILL_API URFRematchVotingUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	FOnRematchVotingSignature OnRematchVotingDelegate;

protected:
	//Begin UUserWidget
	void NativeConstruct() override;
	//End UUserWidget

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UVerticalBox* RootBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UTextBlock* WidgetText;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UHorizontalBox* ButtonsBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UButton* AcceptButton;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UButton* DenyButton;

private:
	UFUNCTION()
	void OnAcceptButtonClicked();

	UFUNCTION()
	void OnDenyButtonClicked();
};
