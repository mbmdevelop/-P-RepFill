#include "Core/GameStates/RFGameState.h"

#include "Net/UnrealNetwork.h"

ARFGameState::ARFGameState()
{
	MatchStartTimeStamp = 0.0;

	MatchEndTimeStamp = 0.0;

	BestMatchTime = 0.0;

	MatchWinnerColor = FLinearColor::Black;
}

void ARFGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ARFGameState, MatchStartTimeStamp);
	DOREPLIFETIME(ARFGameState, MatchEndTimeStamp);
	DOREPLIFETIME(ARFGameState, MatchWinnerColor);
}

void ARFGameState::Auth_SetMatchStartTimeStamp()
{
	if(!HasAuthority())
	{
		return;
	}

	MatchStartTimeStamp = GetServerWorldTimeSeconds();
}

void ARFGameState::Auth_SetMatchEndTimeStamp()
{
	if (!HasAuthority())
	{
		return;
	}

	MatchEndTimeStamp = GetServerWorldTimeSeconds() - MatchStartTimeStamp;
}

void ARFGameState::Auth_ResetMatchTimeStamps()
{
	if (!HasAuthority())
	{
		return;
	}

	MatchStartTimeStamp = 0.0;
	MatchEndTimeStamp = 0.0;
}

void ARFGameState::NetMulticast_SetBestMatchTime_Implementation(double NewTime)
{
	BestMatchTime = NewTime;
}

void ARFGameState::Auth_SetMatchWinnerColor(const FLinearColor& NewColor)
{
	if (!HasAuthority() || MatchWinnerColor == NewColor)
	{
		return;
	}

	MatchWinnerColor = NewColor;
}

double ARFGameState::GetServerMatchTimeSeconds() const
{
	double MatchTime = 0.0;
	if(MatchEndTimeStamp != 0.0)
	{
		MatchTime = MatchEndTimeStamp;
	}
	else
	{
		MatchTime = MatchStartTimeStamp > 0.0 ? GetServerWorldTimeSeconds() - MatchStartTimeStamp : 0.0;
	}

	return MatchTime;
}

double ARFGameState::GetBestMatchTimeSeconds() const
{
	return BestMatchTime;
}

const FLinearColor& ARFGameState::GetMatchWinnerColor() const
{
	return MatchWinnerColor;
}