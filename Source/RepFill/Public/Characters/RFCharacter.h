#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RFCharacter.generated.h"

class ARFHammeringButton;
class UInputAction;
class URFWidgetComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFillingBarPercentUpdatedSignature, float, NewFillingBarPercent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFillingBarFullSignature, ARFCharacter*, RFCharacterInstigator);

UCLASS(Abstract)
class REPFILL_API ARFCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ARFCharacter();

	//Begin AActor
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	void PostInitializeComponents() override;
	void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//End AActor

	//Begin APawn
	void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	//End APawn

	void Auth_SetHammeringButton(ARFHammeringButton* NewHammeringButton);

	void Auth_SetCharacterColor(const FLinearColor& NewColor);
	const FLinearColor& GetCharacterColor() const { return CharacterColor; }

	void Auth_SetFillingBarPercent(float NewFillingBarPercent);

	void HandlePreMatchDisplayingControls();
	void HandlePreMatchWaitingForStartCountdown();

	UPROPERTY(BlueprintAssignable)
	FOnFillingBarPercentUpdatedSignature OnFillingBarPercentUpdatedDelegate;

	FOnFillingBarFullSignature OnFillingBarFullDelegate;

private:
	UFUNCTION()
	void OnFillingBar();

	UFUNCTION(Server, Reliable)
	void Server_TryFillingBar();

	void Cosm_AssignHairMeshMaterialInstance();

	void Cosm_PlayHammeringEffects();

	UPROPERTY(EditDefaultsOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USkeletalMeshComponent> HairMeshComp;

	UPROPERTY(EditDefaultsOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> HammerMeshComp;

	UPROPERTY(EditDefaultsOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	URFWidgetComponent* FillingBarWidgetComp;

	UPROPERTY(EditDefaultsOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<URFWidgetComponent> InputKeyDisplayWidgetComp;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|FillingBar", meta = (AllowPrivateAccess = "true"))
	float FillingCooldown;

	UPROPERTY(EditDefaultsOnly, Category="Parameters|FillingBar", meta = (AllowPrivateAccess = "true"))
	float FillingRate;
	
	UPROPERTY(EditDefaultsOnly, Category="Parameters|Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> FillingBarInputAction;

	float LastFillingAttempTime;

	UPROPERTY()
	UMaterialInstanceDynamic* HairMeshMaterialInstance;

	UPROPERTY(Transient, Replicated)
	TObjectPtr<ARFHammeringButton> HammeringButton;

	UPROPERTY(Transient, ReplicatedUsing = "OnRep_CharacterColor")
	FLinearColor CharacterColor;
	UFUNCTION()
	void OnRep_CharacterColor();

	UPROPERTY(Transient, ReplicatedUsing = "OnRep_FillingBarPercent")
	float FillingBarPercent;
	UFUNCTION()
	void OnRep_FillingBarPercent();
};