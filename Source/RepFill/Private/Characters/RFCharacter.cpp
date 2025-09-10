#include "Characters/RFCharacter.h"

#include "EnhancedInputComponent.h"
#include "Net/UnrealNetwork.h"

#include "Actors/RFHammeringButton.h"
#include "Core/RepFillLog.h"
#include "UI/WidgetComponents/RFWidgetComponent.h"

ARFCharacter::ARFCharacter()
{
 	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	HairMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("HairMeshComp"));
	HairMeshComp->SetupAttachment(GetMesh());

	HammerMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HammerMeshComp"));
	HammerMeshComp->SetupAttachment(GetMesh(), TEXT("hand_rSocket"));

	FillingBarWidgetComp = CreateDefaultSubobject<URFWidgetComponent>(TEXT("FillingBarWidgetComp"));
	FillingBarWidgetComp->SetupAttachment(RootComponent);

	InputKeyDisplayWidgetComp = CreateDefaultSubobject<URFWidgetComponent>(TEXT("InputKeyDisplayWidgetComp"));
	InputKeyDisplayWidgetComp->SetupAttachment(RootComponent);

	FillingCooldown = 0.2f;
	FillingRate = 0.05f;
	LastFillingAttempTime = 0.0f;
	HairMeshMaterialInstance = nullptr;
	HammeringButton = nullptr;
	CharacterColor = FColor::Black;
	FillingBarPercent = 0.0f;
}

void ARFCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(ARFCharacter, HammeringButton, COND_InitialOnly);
	DOREPLIFETIME_CONDITION(ARFCharacter, CharacterColor, COND_InitialOnly);
	DOREPLIFETIME(ARFCharacter, FillingBarPercent);
}

void ARFCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	const UWorld* World = GetWorld();
	if (!IsValid(World) || !World->IsGameWorld())
	{
		return;
	}

	if (!IsRunningDedicatedServer())
	{
		InputKeyDisplayWidgetComp->SetVisibility(false);
	}

	Cosm_AssignHairMeshMaterialInstance();
}

void ARFCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (IsValid(HammeringButton))
	{
		HammeringButton->Auth_SetButtonColor(FLinearColor::Black);
	}
}

void ARFCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComp = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	
	EnhancedInputComp->BindAction(FillingBarInputAction, ETriggerEvent::Triggered, this, &ARFCharacter::OnFillingBar);
}

void ARFCharacter::Auth_SetHammeringButton(ARFHammeringButton* NewHammeringButton)
{
	if (!HasAuthority() || HammeringButton == NewHammeringButton)
	{
		return;
	}

	HammeringButton = NewHammeringButton;
}

void ARFCharacter::Auth_SetCharacterColor(const FLinearColor& NewColor)
{
	if (!HasAuthority() || CharacterColor == NewColor || CharacterColor != FColor::Black)
	{
		return;
	}

	CharacterColor = NewColor;
	OnRep_CharacterColor();

	if (IsValid(HammeringButton))
	{
		HammeringButton->Auth_SetButtonColor(CharacterColor);
	}
}

void ARFCharacter::Auth_SetFillingBarPercent(float NewFillingBarPercent)
{
	if (!HasAuthority() || FillingBarPercent == NewFillingBarPercent)
	{
		return;
	}

	FillingBarPercent = NewFillingBarPercent;
	OnRep_FillingBarPercent();
}

void ARFCharacter::HandlePreMatchDisplayingControls()
{
	if (IsLocallyControlled())
	{
		InputKeyDisplayWidgetComp->SetVisibility(true);
	}
}

void ARFCharacter::HandlePreMatchWaitingForStartCountdown()
{
	if (IsLocallyControlled())
	{
		InputKeyDisplayWidgetComp->SetVisibility(false);
	}
}

void ARFCharacter::OnFillingBar()
{
 	const float CurrentTime = GetWorld()->GetTimeSeconds();
	const float ElapsedSinceLastFillingAttemp = CurrentTime - LastFillingAttempTime;
	if (ElapsedSinceLastFillingAttemp >= FillingCooldown)
	{
		Server_TryFillingBar();

		if (!HasAuthority())
		{
			Cosm_PlayHammeringEffects();
		}
	}
}

void ARFCharacter::Server_TryFillingBar_Implementation()
{
	const float CurrentTime = GetWorld()->GetTimeSeconds();
	const float ElapsedSinceLastFillingAttemp = CurrentTime - LastFillingAttempTime;
	if (ElapsedSinceLastFillingAttemp >= FillingCooldown)
	{
		LastFillingAttempTime = CurrentTime;

		FillingBarPercent += FillingRate;
		if (FillingBarPercent >= 1.0f)
		{
			OnFillingBarFullDelegate.Broadcast(this);
		}
		OnRep_FillingBarPercent();

		Cosm_PlayHammeringEffects();
	}
}

void ARFCharacter::Cosm_AssignHairMeshMaterialInstance()
{
	if(IsRunningDedicatedServer())
	{
		return;
	}

	HairMeshMaterialInstance = HairMeshComp->CreateDynamicMaterialInstance(0);
	if (!IsValid(HairMeshMaterialInstance))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid HairMeshMaterialInstance(UMaterialInstanceDynamic)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}
}

void ARFCharacter::Cosm_PlayHammeringEffects()
{
	if (IsRunningDedicatedServer())
	{
		return;
	}

	USkeletalMeshComponent* SkeletalMeshComp = GetMesh();
	UAnimInstance* AnimInstance = SkeletalMeshComp->GetAnimInstance();
	AnimInstance->Montage_JumpToSection("Hammering");

	if (!IsValid(HammeringButton))
	{
		UE_LOG(LogRepFill, Error, TEXT("%s: Invalid HammeringButton(ARFHammeringButton)"), ANSI_TO_TCHAR(__FUNCTION__));
		return;
	}

	HammeringButton->Cosm_PlayHammeringEffects();
}

void ARFCharacter::OnRep_CharacterColor()
{
	if (IsRunningDedicatedServer())
	{
		return;
	}

	HairMeshMaterialInstance->SetVectorParameterValue(TEXT("Color"), CharacterColor);
}

void ARFCharacter::OnRep_FillingBarPercent()
{
	if (IsRunningDedicatedServer())
	{
		return;
	}

	if (!HasAuthority() && GetLocalRole() == ROLE_SimulatedProxy && FillingBarPercent != 0.0f)
	{
		Cosm_PlayHammeringEffects();
	}

	OnFillingBarPercentUpdatedDelegate.Broadcast(FillingBarPercent);
}