#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RFStartMatchCountdownUserWidget.generated.h"

class USizeBox;
class UTextBlock;

UCLASS(Abstract)
class REPFILL_API URFStartMatchCountdownUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent)
	void PlayCountDownAnim(uint8 InCountdownTime);

private:
	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	USizeBox* RootBox;

	UPROPERTY(BlueprintReadWrite, meta=(BindWidget, AllowPrivateAccess=true))
	UTextBlock* CountdownText;

	UPROPERTY(BlueprintReadWrite, meta=(AllowPrivateAccess=true))
	uint8 CountdownTime;

	UPROPERTY(BlueprintReadWrite, meta=(AllowPrivateAccess=true))
	uint8 CurrentCountdownTime;
};
