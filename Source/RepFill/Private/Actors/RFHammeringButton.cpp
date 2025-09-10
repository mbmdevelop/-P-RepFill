#include "Actors/RFHammeringButton.h"

#include "Net/UnrealNetwork.h"

#include "Core/RepFillLog.h"

ARFHammeringButton::ARFHammeringButton()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));
	RootComponent = RootScene;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseStaticMeshComponent"));
	BaseMesh->SetupAttachment(RootComponent);

	ButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ButtonStaticMeshComponent"));
	ButtonMesh->SetupAttachment(RootComponent);

	ButtonMeshMaterialInstance = nullptr;
	ButtonColor = FColor::Black;
}

void ARFHammeringButton::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ARFHammeringButton, ButtonColor);
}

void ARFHammeringButton::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	const UWorld* World = GetWorld();
	if (!IsValid(World) || !World->IsGameWorld())
	{
		return;
	}

	Cosm_AssignButtonMeshMaterialInstance();
}

void ARFHammeringButton::Auth_SetButtonColor(const FLinearColor& NewColor)
{
	if (!HasAuthority() || ButtonColor == NewColor)
	{
		return;
	}

	ButtonColor = NewColor;
	OnRep_ButtonColor();
}

void ARFHammeringButton::Cosm_PlayHammeringEffects_Implementation()
{

}

void ARFHammeringButton::Cosm_AssignButtonMeshMaterialInstance()
{
	if (IsRunningDedicatedServer())
	{
		return;
	}

	ButtonMeshMaterialInstance = ButtonMesh->CreateDynamicMaterialInstance(0);
	if (!IsValid(ButtonMeshMaterialInstance))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid ButtonMeshMaterialInstance(UMaterialInstanceDynamic)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}
}

void ARFHammeringButton::OnRep_ButtonColor()
{
	if (IsRunningDedicatedServer())
	{
		return;
	}

	ButtonMeshMaterialInstance->SetVectorParameterValue(TEXT("Color"), ButtonColor);
}