#include "UI/WidgetComponents/RFWidgetComponent.h"

#include "Core/RepFillLog.h"

void URFWidgetComponent::InitWidget()
{
	Super::InitWidget();
	
	const UWorld* World = GetWorld();
	if (!IsValid(World) || !World->IsGameWorld())
	{
		return;
	}

	//TODO: I've had to do this because the client’s URFFillingBarUserWidget wasn't appear in the host(ListenServer) game.
	//Clean comment before release!!!!
	const UGameInstance* GameInstance = World->GetGameInstance();
	if (IsValid(GameInstance))
	{
		SetOwnerPlayer(GameInstance->GetFirstGamePlayer());
	}
	
	UUserWidget* UserWidget = GetWidget();
	if(!IsValid(UserWidget))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid UserWidget(UUserWidget)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	UserWidget->Rename(nullptr, this);
}