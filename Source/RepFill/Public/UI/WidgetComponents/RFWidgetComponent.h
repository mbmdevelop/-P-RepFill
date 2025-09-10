#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "RFWidgetComponent.generated.h"

UCLASS()
class REPFILL_API URFWidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()
public:
	//Begin UWidgetComponent
	void InitWidget() override;
	//End UWidgetComponent
};
