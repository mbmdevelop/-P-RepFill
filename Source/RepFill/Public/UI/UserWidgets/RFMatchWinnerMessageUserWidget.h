#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RFMatchWinnerMessageUserWidget.generated.h"

class UCanvasPanel;
class UHorizontalBox;
class UImage;
class UTextBlock;

UCLASS(Abstract)
class REPFILL_API URFMatchWinnerMessageUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent)
	void PlayDisplayAnim();

private:
	const FString GetColorNameFromLinearColor(const FLinearColor& Color) const;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UCanvasPanel* Root;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UHorizontalBox* MainBox;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget, AllowPrivateAccess = true))
	UTextBlock* PlayerText;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget, AllowPrivateAccess = true))
	UTextBlock* MessageText;
};
