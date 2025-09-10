#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RFPlayerController.generated.h"

UENUM()
enum class EMatchState : uint8
{
	None,
	PreMatchWaitingForPlayers,
	PreMatchDisplayingControls,
	PreMatchWaitingForStartCountdown,
	MatchInProgress,
	PostMatchWaitingForEndCountdown,
	PostMatchDisplayingBestMatchTime,
	PostMatchDisplayingMatchWinner,
	PostMatchWaitingForRematchVoting,
	LeavingMap
};

class UInputAction;
class UInputMappingContext;
class URFOnlineSessionSubsystem;

UCLASS(Abstract)
class REPFILL_API ARFPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	ARFPlayerController();

	//Begin AActor
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	void PostInitializeComponents() override;
	void ReceivedPlayer() override;
	void BeginPlay() override;
	//End AActor

	void Auth_SetMatchState(EMatchState NewMatchState);

	UFUNCTION(Server, Reliable)
	void Server_StoreRematchVotingResult(bool RematchVotingResult);

private:
	void SetInputMode(const FInputModeDataBase& InputModeData, bool ShowMouseCursor);

	void SetInputEnabled(bool NewValue);

	bool IsValidMatchStateTransition(EMatchState NewMatchState) const;

	void HandlePreMatchWaitingForPlayers();
	void HandlePreMatchDisplayingControls();
	void HandlePreMatchWaitingForStartCountdown();
	void HandleMatchHasStarted();
	void HandlePostMatchWaitingForEndCountdown();
	void HandlePostMatchDisplayingBestMatchTime();
	void HandlePostMatchDisplayingMatchWinner();
	void HandlePostMatchWaitingForRematchVoting();
	void HandleLeavingMap();

	void Local_SetViewTarget();

	UPROPERTY(EditDefaultsOnly, Category="Parameters|Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> FillingBarInputAction;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|Input", meta=(AllowPrivateAccess=true))
	TSoftObjectPtr<UInputMappingContext> InputMappingContext;

	UPROPERTY(Transient, ReplicatedUsing = "OnRep_MatchStateSet")
	EMatchState MatchState;
	UFUNCTION()
	void OnRep_MatchStateSet();

	TObjectPtr<URFOnlineSessionSubsystem> RFOnlineSessionSubsystem;
};
