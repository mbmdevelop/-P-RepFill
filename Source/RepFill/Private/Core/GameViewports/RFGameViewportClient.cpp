#include "Core/GameViewports/RFGameViewportClient.h"
#include "GameMapsSettings.h"

void URFGameViewportClient::RemapControllerInput(FInputKeyEventArgs& InOutEventArgs)
{
	const int32 NumLocalPlayers = World ? World->GetGameInstance()->GetNumLocalPlayers() : 0;

	if (NumLocalPlayers > 1 && InOutEventArgs.Key.IsGamepadKey() && GetDefault<UGameMapsSettings>()->bOffsetPlayerGamepadIds)
	{
		// Temp cvar in case this change somehow breaks input for any split screen games.
		//if (CVarRemapDeviceIdForOffsetPlayerGamepadIds.GetValueOnAnyThread())
		//{
			const TArray<ULocalPlayer*>& CurrentLocalPlayers = World->GetGameInstance()->GetLocalPlayers();
			if (CurrentLocalPlayers.IsValidIndex(InOutEventArgs.ControllerId) && CurrentLocalPlayers.IsValidIndex(InOutEventArgs.ControllerId + 1))
			{
				const FPlatformUserId DesiredPlatformUser = CurrentLocalPlayers[InOutEventArgs.ControllerId + 1]->GetPlatformUserId();

				IPlatformInputDeviceMapper& DeviceMapper = IPlatformInputDeviceMapper::Get();

				// Check for if this FPlatformUserID already has a primary input device ID. If it does, we can use that
				FInputDeviceId DesiredInputDeviceId = DeviceMapper.GetPrimaryInputDeviceForUser(DesiredPlatformUser);
				if (!DesiredInputDeviceId.IsValid())
				{
					// Otherwise we need to create a new "Fake" input device ID...
					DesiredInputDeviceId = DeviceMapper.AllocateNewInputDeviceId();

					// ...  and map it to our desired platform user so that the PlayerController knows it that this is associated with the local player
					DeviceMapper.Internal_MapInputDeviceToUser(DesiredInputDeviceId, DesiredPlatformUser, EInputDeviceConnectionState::Connected);
				}

				// Say that this input event is from the other local player's input device!
				InOutEventArgs.InputDevice = DesiredInputDeviceId;
			}
		//}

		// We still want to increment the controller ID in case there is any legacy code listening for it
		InOutEventArgs.ControllerId++;
	}
	else if (InOutEventArgs.Key.IsDigital())
	{
		if (!SharedKeyboardKeys.Contains(InOutEventArgs.Key))
		{
			return;
		}

		const uint8 PressedKeyIndex = SharedKeyboardKeys.IndexOfByKey(InOutEventArgs.Key);

		const TArray<ULocalPlayer*>& CurrentLocalPlayers = World->GetGameInstance()->GetLocalPlayers();
		if (!CurrentLocalPlayers.IsValidIndex(PressedKeyIndex))
		{
			return;
		}

		IPlatformInputDeviceMapper& DeviceMapper = IPlatformInputDeviceMapper::Get();
		const FPlatformUserId DesiredPlatformUser = CurrentLocalPlayers[PressedKeyIndex]->GetPlatformUserId();
		FInputDeviceId DesiredInputDeviceId = DeviceMapper.GetPrimaryInputDeviceForUser(DesiredPlatformUser);
		if (!DesiredInputDeviceId.IsValid())
		{
			for (uint8 i = 0; i < (CurrentLocalPlayers.Num() - 1); ++i)
			{
				FInputDeviceId NewInputDeviceId = DeviceMapper.AllocateNewInputDeviceId();
				DeviceMapper.Internal_MapInputDeviceToUser(NewInputDeviceId, CurrentLocalPlayers[i + 1]->GetPlatformUserId(), EInputDeviceConnectionState::Connected);
			}

			DesiredInputDeviceId = DeviceMapper.GetPrimaryInputDeviceForUser(DesiredPlatformUser);
		}

		InOutEventArgs.InputDevice = DesiredInputDeviceId;
		InOutEventArgs.ControllerId++;
	}
	else if (InOutEventArgs.Viewport->IsPlayInEditorViewport() && InOutEventArgs.Key.IsGamepadKey())
	{
		GEngine->RemapGamepadControllerIdForPIE(this, InOutEventArgs.ControllerId);
	}
}

const TArray<FKey>& URFGameViewportClient::GetSharedKeyboardKeys() const
{
	return SharedKeyboardKeys;
}