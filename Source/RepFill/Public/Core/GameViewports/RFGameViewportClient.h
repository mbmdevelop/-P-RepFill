#pragma once

#include "CoreMinimal.h"
#include "Engine/GameViewportClient.h"
#include "RFGameViewportClient.generated.h"

UCLASS(Abstract, Blueprintable)
class REPFILL_API URFGameViewportClient : public UGameViewportClient
{
	GENERATED_BODY()

public:
	//Begin UGameViewportClient
	void RemapControllerInput(FInputKeyEventArgs& InOutEventArgs) override;
	//End UGameViewportClient

	const TArray<FKey>& GetSharedKeyboardKeys() const;

private:
	UPROPERTY(EditDefaultsOnly, Category="Parameters|Input", meta=(AllowPrivateAccess=true))
	TArray<FKey> SharedKeyboardKeys;
};
