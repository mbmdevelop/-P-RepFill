#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "RFSaveGame.generated.h"

UCLASS()
class REPFILL_API URFSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(SaveGame)
	double BestMatchTime;
};
