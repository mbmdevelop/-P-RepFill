#pragma once

#include "CoreMinimal.h"

#include "Interfaces/OnlineSessionInterface.h"
#include "Subsystems/GameInstanceSubsystem.h"

#include "RFOnlineSessionSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRFOnCreateSessionCompleteSignature, bool, Successful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRFOnStartSessionCompleteSignature, bool, Successful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRFOnEndSessionCompleteSignature, bool, Successful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRFOnDestroySessionCompleteSignature, bool, Successful);

DECLARE_MULTICAST_DELEGATE_TwoParams(FRFOnFindSessionsCompleteSignature, const TArray<FOnlineSessionSearchResult>& SessionResults, bool Successful);
DECLARE_MULTICAST_DELEGATE_OneParam(FRFOnJoinSessionCompleteSignature, EOnJoinSessionCompleteResult::Type Result);

typedef FOnCreateSessionComplete::FDelegate FOnCreateSessionCompleteSignature;
typedef FOnStartSessionComplete::FDelegate FOnStartSessionCompleteSignature;
typedef FOnEndSessionComplete::FDelegate FOnEndSessionCompleteSignature;
typedef FOnDestroySessionComplete::FDelegate FOnDestroySessionCompleteSignature;

typedef FOnFindSessionsComplete::FDelegate FOnFindSessionsCompleteSignature;
typedef FOnJoinSessionComplete::FDelegate FOnJoinSessionCompleteSignature;

UCLASS()
class REPFILL_API URFOnlineSessionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	URFOnlineSessionSubsystem();

	void CreateSession(int32 NumPublicConnections, bool IsLANMatch);
	void StartSession();
	void EndSession();
	void DestroySession();

	void FindSessions(int32 MaxSearchResults, bool IsLANQuery);
	void JoinGameSession(const FOnlineSessionSearchResult& SessionResult);

	FRFOnCreateSessionCompleteSignature RFOnCreateSessionCompleteDelegate;
	FRFOnStartSessionCompleteSignature RFOnStartSessionCompleteDelegate;
	FRFOnEndSessionCompleteSignature RFOnEndSessionCompleteDelegate;
	FRFOnDestroySessionCompleteSignature RFOnDestroySessionCompleteDelegate;

	FRFOnFindSessionsCompleteSignature RFOnFindSessionsCompleteDelegate;
	FRFOnJoinSessionCompleteSignature RFOnJoinSessionCompleteDelegate;

protected:
	void OnCreateSessionCompleted(FName SessionName, bool Successful);
	void OnStartSessionCompleted(FName SessionName, bool Successful);
	void OnEndSessionCompleted(FName SessionName, bool Successful);
	void OnDestroySessionCompleted(FName SessionName, bool Successful);

	void OnFindSessionsCompleted(bool Successful); 
	void OnJoinSessionCompleted(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
	bool TryTravelToCurrentSession();

private:
	
	FOnCreateSessionCompleteSignature OnCreateSessionCompleteDelegate;
	FDelegateHandle CreateSessionCompleteDelegateHandle;

	FOnStartSessionCompleteSignature OnStartSessionCompleteDelegate;
	FDelegateHandle StartSessionCompleteDelegateHandle;

	FOnEndSessionCompleteSignature OnEndSessionCompleteDelegate;
	FDelegateHandle EndSessionCompleteDelegateHandle;
	
	FOnDestroySessionCompleteSignature OnDestroySessionCompleteDelegate;
	FDelegateHandle DestroySessionCompleteDelegateHandle;

	FOnFindSessionsCompleteSignature OnFindSessionsCompleteDelegate;
	FDelegateHandle FindSessionsCompleteDelegateHandle;

	FOnJoinSessionCompleteSignature OnJoinSessionCompleteDelegate;
	FDelegateHandle JoinSessionCompleteDelegateHandle;
	
	TSharedPtr<FOnlineSessionSettings> LastSessionSettings;
	TSharedPtr<FOnlineSessionSearch> LastSessionSearch;

	bool CanFindSessions;
};
