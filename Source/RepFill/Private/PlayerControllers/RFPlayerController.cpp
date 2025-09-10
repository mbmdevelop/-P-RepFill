#include "PlayerControllers/RFPlayerController.h"

#include "Camera/CameraActor.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

#include "Characters/RFCharacter.h"
#include "Core/RepFillLog.h"
#include "Core/GameModes/RFMatchGameMode.h"
#include "Core/GameViewports/RFGameViewportClient.h"
#include "Core/Subsystems/RFOnlineSessionSubsystem.h"
#include "UI/HUD/RFMatchHUD.h"

ARFPlayerController::ARFPlayerController()
{
	bAutoManageActiveCameraTarget = false;
	bReplicates = true;

	MyHUD = nullptr;

	MatchState = EMatchState::None;
}

void ARFPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ARFPlayerController, MatchState);
}

void ARFPlayerController::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	const UWorld* World = GetWorld();
	if (!IsValid(World) || !World->IsGameWorld())
	{
		return;
	}

	UGameInstance* GameInstance = GetGameInstance();
	RFOnlineSessionSubsystem = IsValid(GameInstance) ? GameInstance->GetSubsystem<URFOnlineSessionSubsystem>() : nullptr;
	if (!IsValid(RFOnlineSessionSubsystem))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid RFOnlineSessionSubsystem(URFOnlineSessionSubsystem)"), ANSI_TO_TCHAR(__FUNCTION__));
	}

	Local_SetViewTarget();
}

void ARFPlayerController::ReceivedPlayer()
{
	Super::ReceivedPlayer();

	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* EnhancedInputSystem = IsValid(LocalPlayer) ? LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>() : nullptr;
	if (!IsValid(EnhancedInputSystem) || InputMappingContext.IsNull())
	{
		return;
	}

	EnhancedInputSystem->AddMappingContext(InputMappingContext.LoadSynchronous(), 0);

	const int32 LocalPlayerIndex = LocalPlayer->GetIndexInGameInstance();

	UGameInstance* GameInstance = GetGameInstance();
	URFGameViewportClient* RFGameViewport = Cast<URFGameViewportClient>(GameInstance->GetGameViewportClient());
	const TArray<FKey>& SharedKeyboardKeys = RFGameViewport->GetSharedKeyboardKeys();
	InputMappingContext->MapKey(FillingBarInputAction, SharedKeyboardKeys[LocalPlayerIndex]);
}

void ARFPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		ARFMatchHUD* RFMatchHUD = Cast<ARFMatchHUD>(MyHUD);
		if (IsValid(RFMatchHUD))
		{
			RFMatchHUD->OnStoreRematchVotingRequestedDelegate.AddUniqueDynamic(this, &ARFPlayerController::Server_StoreRematchVotingResult);
		}
		else if(IsValid(MyHUD))
		{
			FInputModeUIOnly UIOnlyInputMode;
			UIOnlyInputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			SetInputMode(UIOnlyInputMode, true);

			RFOnlineSessionSubsystem->DestroySession();
		}
	}
}

void ARFPlayerController::Auth_SetMatchState(EMatchState NewMatchState)
{
 	if (!IsValidMatchStateTransition(NewMatchState))
	{
		return;
	}

	MatchState = NewMatchState;
	OnRep_MatchStateSet();
}

bool ARFPlayerController::IsValidMatchStateTransition(EMatchState NewMatchState) const
{
	if (!HasAuthority() || MatchState == NewMatchState)
	{
		return false;
	}

	if (MatchState <= EMatchState::MatchInProgress && NewMatchState == EMatchState::LeavingMap)
	{
		return false;
	}

	return true;
}

void ARFPlayerController::Server_StoreRematchVotingResult_Implementation(bool RematchVotingResult)
{
	const UWorld* World = GetWorld();
	ARFMatchGameMode* RFMatchGameMode = IsValid(World) ? Cast<ARFMatchGameMode>(World->GetAuthGameMode()) : nullptr;
	if (!IsValid(RFMatchGameMode))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid RFMatchGameMode(ARFMatchGameMode)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	RFMatchGameMode->StoreRematchVotingResult(RematchVotingResult);
}

void ARFPlayerController::SetInputMode(const FInputModeDataBase& InputModeData, bool ShowMouseCursor)
{
	APlayerController::SetInputMode(InputModeData);

	SetShowMouseCursor(ShowMouseCursor);
}

void ARFPlayerController::SetInputEnabled(bool NewValue)
{
	APawn* OwnedPawn = GetPawn();

	if (NewValue)
	{
		if (IsValid(OwnedPawn))
		{
			OwnedPawn->EnableInput(this);
		}
		EnableInput(this);
	}
	else
	{
		if (IsValid(OwnedPawn))
		{
			OwnedPawn->DisableInput(this);
		}
		DisableInput(this);
	}
}

void ARFPlayerController::HandlePreMatchWaitingForPlayers()
{
	FInputModeGameAndUI GameAndUIInputMode;
	SetInputMode(GameAndUIInputMode, true);

	SetInputEnabled(false);

	ARFMatchHUD* RFMatchHUD = GetHUD<ARFMatchHUD>();
	if (IsValid(RFMatchHUD))
	{
		RFMatchHUD->HandlePreMatchWaitingForPlayers();
	}
}

void ARFPlayerController::HandlePreMatchDisplayingControls()
{
	FInputModeGameOnly GameOnlyInputMode;
	SetInputMode(GameOnlyInputMode, false);

	SetInputEnabled(false);

	ARFMatchHUD* RFMatchHUD = GetHUD<ARFMatchHUD>();
	if (IsValid(RFMatchHUD))
	{
		RFMatchHUD->HandlePreMatchDisplayingControls();
	}

	ARFCharacter* RFCharacter = GetPawn<ARFCharacter>();
	if (IsValid(RFCharacter))
	{
		RFCharacter->HandlePreMatchDisplayingControls();
	}
}

void ARFPlayerController::HandlePreMatchWaitingForStartCountdown()
{
	FInputModeGameOnly GameOnlyInputMode;
	SetInputMode(GameOnlyInputMode, false);

	SetInputEnabled(false);

	ARFMatchHUD* RFMatchHUD = GetHUD<ARFMatchHUD>();
	if (IsValid(RFMatchHUD))
	{
		RFMatchHUD->HandlePreMatchWaitingForStartCountdown();
	}

	ARFCharacter* RFCharacter = GetPawn<ARFCharacter>();
	if (IsValid(RFCharacter))
	{
		RFCharacter->HandlePreMatchWaitingForStartCountdown();
	}
}

void ARFPlayerController::HandleMatchHasStarted()
{
	SetInputEnabled(true);

	ARFMatchHUD* RFMatchHUD = GetHUD<ARFMatchHUD>();
	if (IsValid(RFMatchHUD))
	{
		RFMatchHUD->HandleMatchHasStarted();
	}
}

void ARFPlayerController::HandlePostMatchWaitingForEndCountdown()
{
	SetInputEnabled(false);

	ARFMatchHUD* RFMatchHUD = GetHUD<ARFMatchHUD>();
	if (IsValid(RFMatchHUD))
	{
		RFMatchHUD->HandlePostMatchWaitingForEndCountdown();
	}
}

void ARFPlayerController::HandlePostMatchDisplayingBestMatchTime()
{
	ARFMatchHUD* RFMatchHUD = GetHUD<ARFMatchHUD>();
	if (IsValid(RFMatchHUD))
	{
		RFMatchHUD->HandlePostMatchDisplayingBestMatchTime();
	}
}

void ARFPlayerController::HandlePostMatchDisplayingMatchWinner()
{
	ARFMatchHUD* RFMatchHUD = GetHUD<ARFMatchHUD>();
	if (IsValid(RFMatchHUD))
	{
		RFMatchHUD->HandlePostMatchDisplayingMatchWinner();
	}
}

void ARFPlayerController::HandlePostMatchWaitingForRematchVoting()
{
	FInputModeUIOnly UIOnlyInputMode;
	UIOnlyInputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(UIOnlyInputMode, true);

	ARFMatchHUD* RFMatchHUD = GetHUD<ARFMatchHUD>();
	if (IsValid(RFMatchHUD))
	{
		RFMatchHUD->HandlePostMatchWaitingRematchVoting();
	}
}

void ARFPlayerController::HandleLeavingMap()
{
	if (IsLocalController())
	{
		UGameplayStatics::OpenLevel(GetWorld(), "L_MainMenuMap_P", true, "Closed");
	}
}

void ARFPlayerController::OnRep_MatchStateSet()
{
	if (IsRunningDedicatedServer())
	{
		return;
	}

	switch (MatchState)
	{
		case EMatchState::None: break;
		case EMatchState::PreMatchWaitingForPlayers: HandlePreMatchWaitingForPlayers(); break;
		case EMatchState::PreMatchDisplayingControls: HandlePreMatchDisplayingControls(); break;
		case EMatchState::PreMatchWaitingForStartCountdown: HandlePreMatchWaitingForStartCountdown(); break;
		case EMatchState::MatchInProgress: HandleMatchHasStarted(); break;
		case EMatchState::PostMatchWaitingForEndCountdown: HandlePostMatchWaitingForEndCountdown(); break;
		case EMatchState::PostMatchDisplayingBestMatchTime: HandlePostMatchDisplayingBestMatchTime(); break;
		case EMatchState::PostMatchDisplayingMatchWinner: HandlePostMatchDisplayingMatchWinner(); break;
		case EMatchState::PostMatchWaitingForRematchVoting: HandlePostMatchWaitingForRematchVoting(); break;
		case EMatchState::LeavingMap: HandleLeavingMap(); break;
		default:break;
	}
}

void ARFPlayerController::Local_SetViewTarget()
{
	if (!IsLocalController())
	{
		return;
	}

	AActor* StaticCamera = UGameplayStatics::GetActorOfClass(GetWorld(), ACameraActor::StaticClass());
	if (!IsValid(StaticCamera))
	{
		return;
	}

	FViewTargetTransitionParams TransitionParams;
	TransitionParams.BlendTime = 0.0f;
	TransitionParams.BlendFunction = EViewTargetBlendFunction::VTBlend_Linear;
	TransitionParams.BlendExp = 0.0f;
	TransitionParams.bLockOutgoing = false;

	ClientSetViewTarget(StaticCamera, TransitionParams);
}