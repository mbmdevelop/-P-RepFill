#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RFHammeringButton.generated.h"

UCLASS(Abstract)
class REPFILL_API ARFHammeringButton : public AActor
{
	GENERATED_BODY()

public:
	ARFHammeringButton();

	//Begin AActor
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	void PostInitializeComponents() override;
	//End AActor

	void Auth_SetButtonColor(const FLinearColor& NewColor);

	UFUNCTION(BlueprintNativeEvent)
	void Cosm_PlayHammeringEffects();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Components")
	TObjectPtr<UStaticMeshComponent> ButtonMesh;

private:
	void Cosm_AssignButtonMeshMaterialInstance();

	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAcces=true))
	TObjectPtr<USceneComponent> RootScene;

	UPROPERTY(EditDefaultsOnly, Category="Components", meta=(AllowPrivateAcces=true))
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	UPROPERTY(Transient, ReplicatedUsing = "OnRep_ButtonColor")
	FLinearColor ButtonColor;
	UFUNCTION()
	void OnRep_ButtonColor();

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> ButtonMeshMaterialInstance;
};