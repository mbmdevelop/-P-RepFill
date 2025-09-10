#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RFInputKeyDisplayUserWidget.generated.h"

class UCanvasPanel;
class UImage;
class UTextBlock;

UCLASS(Abstract)
class REPFILL_API URFInputKeyDisplayUserWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	void NativeConstruct() override;

	UFUNCTION(BlueprintImplementableEvent)
	void PlayIdleAnim();

private:
	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UCanvasPanel* Root;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UImage* ArrowImage;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UTextBlock* InputKeyText;
};
