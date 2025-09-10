#include "Core/GameModes/RFMatchGameMode.h"

#include "GameFramework/GameSession.h"
#include "Kismet/GameplayStatics.h"

#include "Actors/RFHammeringButton.h"
#include "Characters/RFCharacter.h"
#include "Core/GameStates/RFGameState.h"
#include "Core/RepFillLog.h"
#include "Core/SaveGame/RFSaveGame.h"
#include "PlayerControllers/RFPlayerController.h"

ARFMatchGameMode::ARFMatchGameMode()
{
	bDelayedStart = false;

	HammeringButtonClass = nullptr;

	HammeringButtonsSpawnPosOffset = FVector::ZeroVector;

	StartMatchCountdownTime = 0.0f;

	ControlsDisplayingCountdownTime = 0.0f;

	EndMatchMessageDisplayingCountdownTime = 0.0f;

	BestMatchTimeMessageDisplayingCountdownTime = 0.0f;

	MatchWinnerMessageDisplayingCountdownTime = 0.0f;

	PlayerColors.Empty();

	RFSaveGame = nullptr;

	RFGameState = nullptr;

	RFPlayerControllers.Empty();

	HammeringButtons.Empty();

	NumMaxPlayers = 0;

	LastPlayerIndex = -1;

	RematchVotingResults.Empty();
}

void ARFMatchGameMode::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	const UWorld* World = GetWorld();
	if (!IsValid(World) || !World->IsGameWorld())
	{
		return;
	}

	RFGameState = Cast<ARFGameState>(GameState);
	if (!IsValid(RFGameState))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid RFGameState(ARFGameState)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	if (GetNetMode() == ENetMode::NM_Standalone)
	{
		RFSaveGame = Cast<URFSaveGame>(UGameplayStatics::LoadGameFromSlot("RFSaveSlot", 0));
		if (IsValid(RFSaveGame))
		{
			RFGameState->NetMulticast_SetBestMatchTime(RFSaveGame->BestMatchTime);
		}
	}

	if (!IsValid(GameSession))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid GameSession(AGameSession)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	NumMaxPlayers = GameSession->MaxPlayers;

	CreateHammeringButtons();
}

void ARFMatchGameMode::InitializeHUDForPlayer_Implementation(APlayerController* NewPlayer)
{
	if ((LastPlayerIndex + 1) != 0 && GetNetMode() == ENetMode::NM_Standalone)
	{
		return;
	}

	NewPlayer->ClientSetHUD(HUDClass);
}

void ARFMatchGameMode::SetPlayerDefaults(APawn* PlayerPawn)
{
	Super::SetPlayerDefaults(PlayerPawn);

	ARFCharacter* PlayerCharacter = Cast<ARFCharacter>(PlayerPawn);
	if (!IsValid(PlayerCharacter))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid PlayerCharacter(ARFCharacter)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	const uint8 PlayerColorIndex = (LastPlayerIndex + 1) % PlayerColors.Num();
	if (PlayerColors.IsValidIndex(PlayerColorIndex))
	{
		PlayerCharacter->Auth_SetHammeringButton(HammeringButtons[PlayerColorIndex]);
		PlayerCharacter->Auth_SetCharacterColor(PlayerColors[PlayerColorIndex]);
		++LastPlayerIndex;
	}

	PlayerCharacter->OnFillingBarFullDelegate.AddUniqueDynamic(this, &ARFMatchGameMode::OnPlayerFillingBarFull);
}

void ARFMatchGameMode::RestartPlayer(AController* NewPlayer)
{
	if (!IsValid(NewPlayer))
	{
		return;
	}

	const FString PlayerStartTag("PlayerStart" + FString::FromInt(LastPlayerIndex + 1));
	AActor* ActorStartSpot = FindPlayerStart(NewPlayer, PlayerStartTag);
	if (!IsValid(ActorStartSpot) && NewPlayer->StartSpot.IsValid())
	{
		ActorStartSpot = NewPlayer->StartSpot.Get();
	}

	RestartPlayerAtPlayerStart(NewPlayer, ActorStartSpot);
}

void ARFMatchGameMode::FinishRestartPlayer(AController* NewPlayer, const FRotator& StartRotation)
{
	Super::FinishRestartPlayer(NewPlayer, StartRotation);

	ARFPlayerController* NewRFPlayerController = Cast<ARFPlayerController>(NewPlayer);
	if (!IsValid(NewRFPlayerController))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid NewRFPlayerController(ARFPlayerController)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	NewRFPlayerController->Auth_SetMatchState(EMatchState::PreMatchWaitingForPlayers);

	RFPlayerControllers.Add(NewRFPlayerController);

	if (GetNumPlayers() == NumMaxPlayers)
	{
		InitiateControlsDisplayingCountdown();
	}
	else if(GetNetMode() == ENetMode::NM_Standalone)
	{
		UGameplayStatics::CreatePlayer(GetWorld(), -1, true);
	}
}

void ARFMatchGameMode::EndMatch()
{
	RFGameState->Auth_SetMatchEndTimeStamp();

	InitiateEndMatchMessageDisplayingCountdown();
}

void ARFMatchGameMode::Logout(AController* ExitingController)
{
	Super::Logout(ExitingController);

	ARFPlayerController* PlayerController = Cast<ARFPlayerController>(ExitingController);
	if(IsValid(PlayerController))
	{
		ARFCharacter* PlayerCharacter = Cast<ARFCharacter>(PlayerController->GetPawn());
		if (IsValid(PlayerCharacter))
		{
			PlayerCharacter->OnFillingBarFullDelegate.RemoveDynamic(this, &ARFMatchGameMode::OnPlayerFillingBarFull);
		}

		RFPlayerControllers.Remove(PlayerController);
		--LastPlayerIndex;
	}

	if (GetNumPlayers() <= 1)
	{
		LeaveMap();
	}
}

void ARFMatchGameMode::StoreRematchVotingResult(bool RematchVotingResult)
{
	RematchVotingResults.Add(RematchVotingResult);

	if (GetNumPlayers() == RematchVotingResults.Num() || GetNetMode() == ENetMode::NM_Standalone)
	{
		EvaluateRematchVotingResult();
	}
}

const TArray<FLinearColor>& ARFMatchGameMode::GetPlayerColors() const
{
	return PlayerColors;
}

void ARFMatchGameMode::CreateHammeringButtons()
{
	HammeringButtons.Reserve(NumMaxPlayers);

	for (int i = 0; i < NumMaxPlayers; ++i)
	{
		const FString PlayerStartTag("PlayerStart" + FString::FromInt(i));
		AActor* PlayerStartActor = FindPlayerStart(nullptr, PlayerStartTag);
		const FVector SpawnLocation = PlayerStartActor->GetActorLocation() + HammeringButtonsSpawnPosOffset;
		const FRotator SpawnRotation = PlayerStartActor->GetActorRotation();

		FActorSpawnParameters SpawnParams;
		SpawnParams.Name = FName(FString("HammeringButton" + FString::FromInt(i)));
		SpawnParams.Owner = this;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		ARFHammeringButton* NewHammeringButton = GetWorld()->SpawnActor<ARFHammeringButton>(HammeringButtonClass, SpawnLocation, SpawnRotation, SpawnParams);
		HammeringButtons.Emplace(NewHammeringButton);
	}
}

void ARFMatchGameMode::CheckHammeringButtonRemoval()
{
	const int32 NumHammeringButtons = HammeringButtons.Num();
	const int32 Dif = NumHammeringButtons - GetNumPlayers();
	if (!Dif)
	{
		return;
	}

	for (int i = NumHammeringButtons; i > (NumHammeringButtons - Dif); --i)
	{
		HammeringButtons[i - 1]->Destroy();
		HammeringButtons.RemoveAt(i - 1);
	}
}

bool ARFMatchGameMode::TryToUpdateBestMatchTime()
{
	const double MatchTime = RFGameState->GetServerMatchTimeSeconds();
  	const double CurrentBestMatchTime = RFGameState->GetBestMatchTimeSeconds();

	if (MatchTime >= CurrentBestMatchTime && CurrentBestMatchTime != 0.0)
	{
		return false;
	}

	RFGameState->NetMulticast_SetBestMatchTime(MatchTime);

	if (GetNetMode() == ENetMode::NM_Standalone)
	{
		if (!IsValid(RFSaveGame))
		{
			RFSaveGame = Cast<URFSaveGame>(UGameplayStatics::CreateSaveGameObject(URFSaveGame::StaticClass()));
		}

		RFSaveGame->BestMatchTime = MatchTime;
		UGameplayStatics::SaveGameToSlot(RFSaveGame, "RFSaveSlot", 0);
	}

	return true;
}

void ARFMatchGameMode::LeaveMap()
{
	LocalMulti_RemovePlayersExceptMain();

	SetPlayersMatchState(EMatchState::LeavingMap);
}

void ARFMatchGameMode::RestartMatch()
{
	RFGameState->Auth_ResetMatchTimeStamps();

	ResetPlayers();

	CheckHammeringButtonRemoval();

	InitiateStartMatchCountdown();
}

void ARFMatchGameMode::ResetPlayers()
{
	for (ARFPlayerController* RFPlayerController : RFPlayerControllers)
	{
		if (!IsValid(RFPlayerController))
		{
			continue;
		}

		RFPlayerController->Auth_SetMatchState(EMatchState::PreMatchWaitingForStartCountdown);

		ARFCharacter* RFCharacter = RFPlayerController->GetPawn<ARFCharacter>();
		if (!IsValid(RFCharacter))
		{
			continue;
		}

		RFCharacter->Auth_SetFillingBarPercent(0.0f);
	}
}

void ARFMatchGameMode::LocalMulti_RemovePlayersExceptMain()
{
	if (GetNetMode() != ENetMode::NM_Standalone || GetNumPlayers() <= 1)
	{
		return;
	}

	for (uint8 i = NumMaxPlayers; i > 1; --i)
	{
		UGameplayStatics::RemovePlayer(RFPlayerControllers[i - 1], false);
	}
}

void ARFMatchGameMode::SetPlayersMatchState(EMatchState NewMatchState)
{
	for(ARFPlayerController* RFPlayerController : RFPlayerControllers)
	{
		if(!IsValid(RFPlayerController))
		{
			UE_LOG(LogRepFill, Error, TEXT("%s: Invalid RFPlayerController(ARFPlayerController)"), ANSI_TO_TCHAR(__FUNCTION__));
			continue;
		}

		RFPlayerController->Auth_SetMatchState(NewMatchState);
	}
}

void ARFMatchGameMode::EvaluateRematchVotingResult()
{
	bool RematchVotingSuccesful = true;
	for (bool RematchVotingResult : RematchVotingResults)
	{
		RematchVotingSuccesful = RematchVotingSuccesful && RematchVotingResult;
	}

	RematchVotingResults.Empty();

	if (RematchVotingSuccesful)
	{
		RestartMatch();
	}
	else
	{
		LeaveMap();
	}
}

void ARFMatchGameMode::InitiateControlsDisplayingCountdown()
{
	SetPlayersMatchState(EMatchState::PreMatchDisplayingControls);

	FTimerManager& TimerMngr = GetWorld()->GetTimerManager();
	TimerMngr.SetTimer(ControlsDisplayingCountdownTimerHandle, this, &ARFMatchGameMode::InitiateStartMatchCountdown, ControlsDisplayingCountdownTime, false);
}

void ARFMatchGameMode::InitiateStartMatchCountdown()
{
	SetPlayersMatchState(EMatchState::PreMatchWaitingForStartCountdown);

	FTimerManager& TimerMngr = GetWorld()->GetTimerManager();
	TimerMngr.SetTimer(StartMatchCountdownTimerHandle, this, &ARFMatchGameMode::OnStartMatchCountdownFinished, StartMatchCountdownTime, false);
}

void ARFMatchGameMode::InitiateEndMatchMessageDisplayingCountdown()
{
	SetPlayersMatchState(EMatchState::PostMatchWaitingForEndCountdown);

	FTimerManager& TimerMngr = GetWorld()->GetTimerManager();
	TimerMngr.SetTimer(EndMatchMessageDisplayingCountdownTimerHandle, this, &ARFMatchGameMode::OnEndMatchMessageDisplayingCountdownFinished, EndMatchMessageDisplayingCountdownTime, false);
}

void ARFMatchGameMode::InitiateBestMatchTimeMessageDisplayingCountdown()
{
	SetPlayersMatchState(EMatchState::PostMatchDisplayingBestMatchTime);

	FTimerManager& TimerMngr = GetWorld()->GetTimerManager();
	TimerMngr.SetTimer(BestMatchTimeMessageDisplayingCountdownTimerHandle, this, &ARFMatchGameMode::InitiateMatchWinnerMessageDisplayingCountdown, BestMatchTimeMessageDisplayingCountdownTime, false);
}

void ARFMatchGameMode::InitiateMatchWinnerMessageDisplayingCountdown()
{
	SetPlayersMatchState(EMatchState::PostMatchDisplayingMatchWinner);

	FTimerManager& TimerMngr = GetWorld()->GetTimerManager();
	TimerMngr.SetTimer(BestMatchTimeMessageDisplayingCountdownTimerHandle, this, &ARFMatchGameMode::OnMatchWinnerMessageDisplayingCountdownFinished, BestMatchTimeMessageDisplayingCountdownTime, false);
}

void ARFMatchGameMode::OnStartMatchCountdownFinished()
{
	SetPlayersMatchState(EMatchState::MatchInProgress);

	RFGameState->Auth_SetMatchStartTimeStamp();
}

void ARFMatchGameMode::OnEndMatchMessageDisplayingCountdownFinished()
{
	const bool BestMatchTimeUpdated = TryToUpdateBestMatchTime();
	if (BestMatchTimeUpdated)
	{
		InitiateBestMatchTimeMessageDisplayingCountdown();
	}
	else
	{
		InitiateMatchWinnerMessageDisplayingCountdown();
	}
}

void ARFMatchGameMode::OnMatchWinnerMessageDisplayingCountdownFinished()
{
	SetPlayersMatchState(EMatchState::PostMatchWaitingForRematchVoting);
}

void ARFMatchGameMode::OnPlayerFillingBarFull(ARFCharacter* RFCharacterInstigator)
{
	RFGameState->Auth_SetMatchWinnerColor(RFCharacterInstigator->GetCharacterColor());

	EndMatch();
}