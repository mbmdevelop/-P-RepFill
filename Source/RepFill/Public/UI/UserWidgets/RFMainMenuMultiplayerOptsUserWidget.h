#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RFMainMenuMultiplayerOptsUserWidget.generated.h"

class UButton;
class UVerticalBox;

UCLASS(Abstract)
class REPFILL_API URFMainMenuMultiplayerOptsUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UVerticalBox* RootBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UButton* LocalMultiButton;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UButton* OnlineMultiButton;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UButton* QuitButton;
};
