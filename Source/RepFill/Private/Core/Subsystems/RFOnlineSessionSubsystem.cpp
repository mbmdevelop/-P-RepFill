#include "Core/Subsystems/RFOnlineSessionSubsystem.h"

#include "Kismet/GameplayStatics.h"
#include "Online/OnlineSessionNames.h"
#include "OnlineSessionSettings.h"
#include "OnlineSubsystemUtils.h"

URFOnlineSessionSubsystem::URFOnlineSessionSubsystem()
{
	OnCreateSessionCompleteDelegate = FOnCreateSessionCompleteSignature::CreateUObject(this, &URFOnlineSessionSubsystem::OnCreateSessionCompleted);
	OnStartSessionCompleteDelegate = FOnStartSessionCompleteSignature::CreateUObject(this, &URFOnlineSessionSubsystem::OnStartSessionCompleted);
	OnEndSessionCompleteDelegate = FOnEndSessionCompleteSignature::CreateUObject(this, &URFOnlineSessionSubsystem::OnEndSessionCompleted);
	OnDestroySessionCompleteDelegate = FOnDestroySessionCompleteSignature::CreateUObject(this, &URFOnlineSessionSubsystem::OnDestroySessionCompleted);

	OnFindSessionsCompleteDelegate = FOnFindSessionsCompleteSignature::CreateUObject(this, &URFOnlineSessionSubsystem::OnFindSessionsCompleted);
	OnJoinSessionCompleteDelegate = FOnJoinSessionCompleteSignature::CreateUObject(this, &URFOnlineSessionSubsystem::OnJoinSessionCompleted);

	CanFindSessions = true;
}

void URFOnlineSessionSubsystem::CreateSession(int32 NumPublicConnections, bool IsLANMatch)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (!SessionInterface.IsValid())
	{
		RFOnCreateSessionCompleteDelegate.Broadcast(false);
		return;
	}

	LastSessionSettings = MakeShareable(new FOnlineSessionSettings());
	LastSessionSettings->NumPrivateConnections = 0;
	LastSessionSettings->NumPublicConnections = NumPublicConnections;
	LastSessionSettings->bAllowInvites = true;
	LastSessionSettings->bAllowJoinInProgress = true;
	LastSessionSettings->bAllowJoinViaPresence = true;
	LastSessionSettings->bAllowJoinViaPresenceFriendsOnly = true;
	LastSessionSettings->bIsDedicated = false;
	LastSessionSettings->bUsesPresence = true;
	LastSessionSettings->bIsLANMatch = IsLANMatch;
	LastSessionSettings->bShouldAdvertise = true;

	LastSessionSettings->Set(SETTING_MAPNAME, FString("L_MainMenuMap_P"), EOnlineDataAdvertisementType::ViaOnlineService);

	CreateSessionCompleteDelegateHandle = SessionInterface->AddOnCreateSessionCompleteDelegate_Handle(OnCreateSessionCompleteDelegate);

	const ULocalPlayer* LocalPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	const bool SessionCreatedSuccessfully = SessionInterface->CreateSession(
		*LocalPlayer->GetPreferredUniqueNetId(),
		NAME_GameSession,
		*LastSessionSettings
	);
	if (!SessionCreatedSuccessfully)
	{
		SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateSessionCompleteDelegateHandle);

		RFOnCreateSessionCompleteDelegate.Broadcast(false);
	}
}

void URFOnlineSessionSubsystem::StartSession()
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (!SessionInterface.IsValid())
	{
		RFOnStartSessionCompleteDelegate.Broadcast(false);
		return;
	}

	StartSessionCompleteDelegateHandle = SessionInterface->AddOnStartSessionCompleteDelegate_Handle(OnStartSessionCompleteDelegate);

	const bool SessionStartedSuccessfully = SessionInterface->StartSession(NAME_GameSession);
	if (!SessionStartedSuccessfully)
	{
		SessionInterface->ClearOnStartSessionCompleteDelegate_Handle(StartSessionCompleteDelegateHandle);

		RFOnStartSessionCompleteDelegate.Broadcast(false);
	}
}

void URFOnlineSessionSubsystem::EndSession()
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (!SessionInterface.IsValid())
	{
		RFOnEndSessionCompleteDelegate.Broadcast(false);
		return;
	}

	EndSessionCompleteDelegateHandle = SessionInterface->AddOnEndSessionCompleteDelegate_Handle(OnEndSessionCompleteDelegate);

	const bool SessionEndedSuccessfully = SessionInterface->EndSession(NAME_GameSession);
	if (!SessionEndedSuccessfully)
	{
		SessionInterface->ClearOnEndSessionCompleteDelegate_Handle(EndSessionCompleteDelegateHandle);

		RFOnEndSessionCompleteDelegate.Broadcast(false);
	}
}

void URFOnlineSessionSubsystem::DestroySession()
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (!SessionInterface.IsValid())
	{
		RFOnDestroySessionCompleteDelegate.Broadcast(false);
		return;
	}

	DestroySessionCompleteDelegateHandle = SessionInterface->AddOnDestroySessionCompleteDelegate_Handle(OnDestroySessionCompleteDelegate);

	const bool SessionDestroyedSuccessfully = SessionInterface->DestroySession(NAME_GameSession);
	if (!SessionDestroyedSuccessfully)
	{
		SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(DestroySessionCompleteDelegateHandle);

		RFOnDestroySessionCompleteDelegate.Broadcast(false);
	}
}

void URFOnlineSessionSubsystem::FindSessions(int32 MaxSearchResults, bool IsLANQuery)
{
	if(!CanFindSessions)
	{
		return;
	}

	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (!SessionInterface.IsValid())
	{
		RFOnFindSessionsCompleteDelegate.Broadcast(TArray<FOnlineSessionSearchResult>(), false);
		return;
	}

	FindSessionsCompleteDelegateHandle = SessionInterface->AddOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteDelegate);

	LastSessionSearch = MakeShareable(new FOnlineSessionSearch());
	LastSessionSearch->MaxSearchResults = MaxSearchResults;
	LastSessionSearch->bIsLanQuery = IsLANQuery;

	LastSessionSearch->QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);

	const ULocalPlayer* LocalPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	const bool SessionsFoundSuccessfully = SessionInterface->FindSessions(*LocalPlayer->GetPreferredUniqueNetId(), LastSessionSearch.ToSharedRef());

	CanFindSessions = !SessionsFoundSuccessfully;

	if (!SessionsFoundSuccessfully)
	{
		SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindSessionsCompleteDelegateHandle);

		RFOnFindSessionsCompleteDelegate.Broadcast(TArray<FOnlineSessionSearchResult>(), false);
	}
}

void URFOnlineSessionSubsystem::JoinGameSession(const FOnlineSessionSearchResult& SessionResult)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (!SessionInterface.IsValid())
	{
		RFOnJoinSessionCompleteDelegate.Broadcast(EOnJoinSessionCompleteResult::UnknownError);
		return;
	}

	JoinSessionCompleteDelegateHandle = SessionInterface->AddOnJoinSessionCompleteDelegate_Handle(OnJoinSessionCompleteDelegate);

	const ULocalPlayer* LocalPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	const bool SessionJoinedSuccessfully = SessionInterface->JoinSession(*LocalPlayer->GetPreferredUniqueNetId(), NAME_GameSession, SessionResult);
	if (!SessionJoinedSuccessfully)
	{
		SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionCompleteDelegateHandle);

		RFOnJoinSessionCompleteDelegate.Broadcast(EOnJoinSessionCompleteResult::UnknownError);
	}
}

void URFOnlineSessionSubsystem::OnCreateSessionCompleted(FName SessionName, bool Successful)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (SessionInterface.IsValid())
	{
		SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateSessionCompleteDelegateHandle);
	}

	RFOnCreateSessionCompleteDelegate.Broadcast(Successful);

	UGameplayStatics::OpenLevel(GetWorld(), "L_MatchMap_P", true, FString("Listen?MaxPlayers=" + FString::FromInt(LastSessionSettings->NumPublicConnections)));
}

void URFOnlineSessionSubsystem::OnStartSessionCompleted(FName SessionName, bool Successful)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (SessionInterface.IsValid())
	{
		SessionInterface->ClearOnStartSessionCompleteDelegate_Handle(StartSessionCompleteDelegateHandle);
	}

	RFOnStartSessionCompleteDelegate.Broadcast(Successful);
}

void URFOnlineSessionSubsystem::OnEndSessionCompleted(FName SessionName, bool Successful)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());;
	if (SessionInterface.IsValid())
	{
		SessionInterface->ClearOnEndSessionCompleteDelegate_Handle(EndSessionCompleteDelegateHandle);
	}

	RFOnEndSessionCompleteDelegate.Broadcast(Successful);
}

void URFOnlineSessionSubsystem::OnDestroySessionCompleted(FName SessionName, bool Successful)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (SessionInterface.IsValid())
	{
		SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(DestroySessionCompleteDelegateHandle);
	}

	RFOnDestroySessionCompleteDelegate.Broadcast(Successful);
}

void URFOnlineSessionSubsystem::OnFindSessionsCompleted(bool Successful)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (SessionInterface)
	{
		SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindSessionsCompleteDelegateHandle);
	}

	if (LastSessionSearch->SearchResults.Num() <= 0)
	{
		RFOnFindSessionsCompleteDelegate.Broadcast(TArray<FOnlineSessionSearchResult>(), Successful);

		CanFindSessions = true;

		return;
	}

	RFOnFindSessionsCompleteDelegate.Broadcast(LastSessionSearch->SearchResults, Successful);

	CanFindSessions = true;
}

void URFOnlineSessionSubsystem::OnJoinSessionCompleted(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (SessionInterface)
	{
		SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionCompleteDelegateHandle);
	}

	RFOnJoinSessionCompleteDelegate.Broadcast(Result);

	TryTravelToCurrentSession();
}

bool URFOnlineSessionSubsystem::TryTravelToCurrentSession()
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (!SessionInterface.IsValid())
	{
		return false;
	}

	FString ConnectString;
	const bool ConnectStringResolvedSuccesfully = SessionInterface->GetResolvedConnectString(NAME_GameSession, ConnectString);
	if (!ConnectStringResolvedSuccesfully)
	{
		return false;
	}

	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	PlayerController->ClientTravel(ConnectString, TRAVEL_Absolute);

	return true;
}