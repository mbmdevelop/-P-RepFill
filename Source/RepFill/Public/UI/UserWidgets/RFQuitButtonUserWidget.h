#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RFQuitButtonUserWidget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnQuitRequestedSignature);

class UButton;
class USizeBox;

UCLASS(Abstract)
class REPFILL_API URFQuitButtonUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	FOnQuitRequestedSignature OnQuitRequestedDelegate;

protected:
	//Begin UUserWidget
	void NativeConstruct() override;
	//End UUserWidget

private:
	UFUNCTION()
	void OnQuitButtonClicked();

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	USizeBox* RootBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess = true))
	UButton* QuitButton;
};
