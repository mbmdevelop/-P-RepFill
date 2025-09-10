#include "UI/UserWidgets/RFInputKeyDisplayUserWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/WidgetComponent.h"
#include "Kismet/KismetSystemLibrary.h"

#include "Characters/RFCharacter.h"
#include "Core/GameViewports/RFGameViewportClient.h"
#include "Core/RepFillLog.h"

void URFInputKeyDisplayUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UWidgetComponent* OwnerWidgetComp = Cast<UWidgetComponent>(UKismetSystemLibrary::GetOuterObject(this));
	ARFCharacter* RFCharacter = IsValid(OwnerWidgetComp) ? Cast<ARFCharacter>(OwnerWidgetComp->GetOwner()) : nullptr;
	if (!IsValid(RFCharacter))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid RFCharacter(ARFCharacter)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	ArrowImage->SetColorAndOpacity(RFCharacter->GetCharacterColor());

	UGameInstance* GameInstance = GetGameInstance();
	URFGameViewportClient* RFGameViewport = Cast<URFGameViewportClient>(GameInstance->GetGameViewportClient());
	const TArray<FKey>& SharedKeyboardKeys = RFGameViewport->GetSharedKeyboardKeys();

	APlayerController* PlayerController = Cast<APlayerController>(RFCharacter->GetController());
	ULocalPlayer* LocalPlayer = IsValid(PlayerController) ? PlayerController->GetLocalPlayer() : nullptr;
	if (!IsValid(LocalPlayer))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid LocalPlayer(ULocalPlayer)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	const int32 LocalPlayerIndex = LocalPlayer->GetIndexInGameInstance();
	InputKeyText->SetText(SharedKeyboardKeys[LocalPlayerIndex].GetDisplayName());

	PlayIdleAnim();
}