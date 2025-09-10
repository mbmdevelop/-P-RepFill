#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "RFGameState.generated.h"

UCLASS()
class REPFILL_API ARFGameState : public AGameState
{
	GENERATED_BODY()

public:
	ARFGameState();

	//Begin AActor
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//End AActor

	void Auth_SetMatchStartTimeStamp();

	void Auth_SetMatchEndTimeStamp();

	void Auth_ResetMatchTimeStamps();

	UFUNCTION(NetMulticast, Reliable)
	void NetMulticast_SetBestMatchTime(double NewTime);

	void Auth_SetMatchWinnerColor(const FLinearColor& NewColor);

	double GetServerMatchTimeSeconds() const;

	double GetBestMatchTimeSeconds() const;

	const FLinearColor& GetMatchWinnerColor() const;

private:
	UPROPERTY(Transient, Replicated)
	double MatchStartTimeStamp;

	UPROPERTY(Transient, Replicated)
	double MatchEndTimeStamp;

	UPROPERTY(Transient, Replicated)
	FLinearColor MatchWinnerColor;

	double BestMatchTime;
};
