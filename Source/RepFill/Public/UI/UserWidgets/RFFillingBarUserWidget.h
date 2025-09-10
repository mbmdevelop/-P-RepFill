#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RFFillingBarUserWidget.generated.h"

class UProgressBar;

UCLASS(Abstract)
class REPFILL_API URFFillingBarUserWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	//Begin UUserWidget
	void NativeConstruct() override;
	//End UUserWidget

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	UProgressBar* FillingBar;

private:
	UFUNCTION()
	void OnFillingBarPercentUpdateda(float NewFillingBarPercent);
};