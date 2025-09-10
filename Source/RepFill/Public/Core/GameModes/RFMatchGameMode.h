#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "RFMatchGameMode.generated.h"

enum class EMatchState : uint8;

class ARFCharacter;
class ARFGameState;
class ARFHammeringButton;
class ARFPlayerController;
class URFSaveGame;

UCLASS(Abstract)
class REPFILL_API ARFMatchGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	ARFMatchGameMode();

	// Begin AGameModeBase
	void PostInitializeComponents() override;

	void InitializeHUDForPlayer_Implementation(APlayerController* NewPlayer) override;

	void SetPlayerDefaults(APawn* PlayerPawn) override;

	void RestartPlayer(AController* NewPlayer) override;

	void FinishRestartPlayer(AController* NewPlayer, const FRotator& StartRotation) override;

	void EndMatch() override;

	void Logout(AController* ExitingController) override;
	// End AGameModeBase

	void StoreRematchVotingResult(bool RematchVotingResult);

	const TArray<FLinearColor>& GetPlayerColors() const;

private:
	void CreateHammeringButtons();

	void CheckHammeringButtonRemoval();

	bool TryToUpdateBestMatchTime();

	void LeaveMap();

	void RestartMatch();

	void ResetPlayers();

	void LocalMulti_RemovePlayersExceptMain();

	void SetPlayersMatchState(EMatchState NewMatchState);

	void EvaluateRematchVotingResult();

	void InitiateControlsDisplayingCountdown();

	UFUNCTION()
	void InitiateStartMatchCountdown();

	void InitiateEndMatchMessageDisplayingCountdown();

	void InitiateBestMatchTimeMessageDisplayingCountdown();

	UFUNCTION()
	void InitiateMatchWinnerMessageDisplayingCountdown();

	UFUNCTION()
	void OnStartMatchCountdownFinished();

	UFUNCTION()
	void OnEndMatchMessageDisplayingCountdownFinished();

	UFUNCTION()
	void OnMatchWinnerMessageDisplayingCountdownFinished();

	UFUNCTION()
	void OnPlayerFillingBarFull(ARFCharacter* RFCharacterInstigator);

	UPROPERTY(EditDefaultsOnly, Category = "Parameters|HammeringButtons", meta=(AllowPrivateAccess=true))
	TSubclassOf<ARFHammeringButton> HammeringButtonClass;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters|HammeringButtons", meta=(AllowPrivateAccess=true))
	FVector HammeringButtonsSpawnPosOffset;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters|Timers", meta=(AllowPrivateAccess=true))
	float StartMatchCountdownTime;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters|Timers", meta=(AllowPrivateAccess=true))
	float ControlsDisplayingCountdownTime;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters|Timers", meta=(AllowPrivateAccess=true))
	float EndMatchMessageDisplayingCountdownTime;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters|Timers", meta=(AllowPrivateAccess=true))
	float BestMatchTimeMessageDisplayingCountdownTime;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters|Timers", meta=(AllowPrivateAccess=true))
	float MatchWinnerMessageDisplayingCountdownTime;

	UPROPERTY(EditDefaultsOnly, Category = "Parameters", meta=(ArrayClamp=4, AllowPrivateAccess=true))
	TArray<FLinearColor> PlayerColors;

	UPROPERTY()
	TObjectPtr<URFSaveGame> RFSaveGame;

	UPROPERTY()
	ARFGameState* RFGameState;

	UPROPERTY()
	TArray<ARFPlayerController*> RFPlayerControllers;

	TArray<TObjectPtr<ARFHammeringButton>> HammeringButtons;

	uint8 NumMaxPlayers;

	int8 LastPlayerIndex;

	TArray<bool>RematchVotingResults;

	FTimerHandle StartMatchCountdownTimerHandle;

	FTimerHandle ControlsDisplayingCountdownTimerHandle;

	FTimerHandle EndMatchMessageDisplayingCountdownTimerHandle;

	FTimerHandle BestMatchTimeMessageDisplayingCountdownTimerHandle;

	FTimerHandle MatchWinnerMessageDisplayingCountdownTimerHandle;
};