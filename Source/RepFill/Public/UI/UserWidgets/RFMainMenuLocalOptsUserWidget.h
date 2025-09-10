#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RFMainMenuLocalOptsUserWidget.generated.h"

class UButton;
class UEditableTextBox;
class UVerticalBox;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLocalOptsConfirmedSignature, uint8, NumPlayers);

UCLASS()
class REPFILL_API URFMainMenuLocalOptsUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	FOnLocalOptsConfirmedSignature OnLocalOptsConfirmedDelegate;

protected:
	//Begin UUserWidget
	void NativeConstruct() override;
	//End UUserWidget

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UVerticalBox* RootBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UEditableTextBox* NumPlayersSelectionBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UButton* ConfirmButton;

private:
	UFUNCTION()
	void OnConfirmButtonClicked();
};
