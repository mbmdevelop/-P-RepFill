#include "UI/UserWidgets/RFFillingBarUserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/WidgetComponent.h"
#include "Kismet/KismetSystemLibrary.h"

#include "Characters/RFCharacter.h"
#include "Core/RepFillLog.h"

void URFFillingBarUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UWidgetComponent* OwnerWidgetComp = Cast<UWidgetComponent>(UKismetSystemLibrary::GetOuterObject(this));
	ARFCharacter* RFCharacter = IsValid(OwnerWidgetComp) ? Cast<ARFCharacter>(OwnerWidgetComp->GetOwner()) : nullptr;
	if (!IsValid(RFCharacter))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid RFCharacter(ARFCharacter)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	RFCharacter->OnFillingBarPercentUpdatedDelegate.AddUniqueDynamic(this, &URFFillingBarUserWidget::OnFillingBarPercentUpdateda);
		
	FillingBar->SetFillColorAndOpacity(RFCharacter->GetCharacterColor());
}

void URFFillingBarUserWidget::OnFillingBarPercentUpdateda(float NewFillingBarPercent)
{
	FillingBar->SetPercent(NewFillingBarPercent);
}