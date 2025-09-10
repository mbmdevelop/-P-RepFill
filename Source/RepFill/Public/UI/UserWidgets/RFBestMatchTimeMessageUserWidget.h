#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RFBestMatchTimeMessageUserWidget.generated.h"

class UCanvasPanel;
class UHorizontalBox;
class UImage;
class UTextBlock;
class UVerticalBox;

UCLASS(Abstract)
class REPFILL_API URFBestMatchTimeMessageUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent)
	void PlayDisplayAnim();

private:
	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UCanvasPanel* Root;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UVerticalBox* MainBox;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget, AllowPrivateAccess = true))
	UTextBlock* MessageText;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UHorizontalBox* BestMatchTimeBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UImage* CrownImage;
	
	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UTextBlock* BestMatchTimeText;
};