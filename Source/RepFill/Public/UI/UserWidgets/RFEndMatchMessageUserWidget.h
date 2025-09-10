#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RFEndMatchMessageUserWidget.generated.h"

class UCanvasPanel;
class UTextBlock;

UCLASS(Abstract)
class REPFILL_API URFEndMatchMessageUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintImplementableEvent)
	void PlayDisplayAnim();

private:
	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UCanvasPanel* Root;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget, AllowPrivateAccess = true))
	UTextBlock* MessageText;
};
