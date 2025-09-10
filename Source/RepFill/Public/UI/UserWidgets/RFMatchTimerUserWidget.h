#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RFMatchTimerUserWidget.generated.h"

class UCanvasPanel;
class UHorizontalBox;
class UImage;
class UTextBlock;
class UVerticalBox;

UCLASS(Abstract)
class REPFILL_API URFMatchTimerUserWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	//Begin UUserWidget
	void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	//End UUserWidget

private:
	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UCanvasPanel* Root;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UVerticalBox* MainBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UHorizontalBox* BestMatchTimeBox;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget, AllowPrivateAccess = true))
	UImage* CrownImage;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget, AllowPrivateAccess = true))
	UTextBlock* BestMatchTimeText;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget, AllowPrivateAccess = true))
	UTextBlock* CurrentMatchTimeText;
};
