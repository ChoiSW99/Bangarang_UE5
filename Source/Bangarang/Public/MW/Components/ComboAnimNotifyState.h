// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ComboAnimNotifyState.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UComboAnimNotifyState : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = "Input")
	class UInputAction* IA_Combo;

private:
	class AMW_Character* player;
	class UPlayerAnimInstance* animInstance;
	class APlayerController* pc;
	class UEnhancedInputComponent* input;

	int32 bindingIndex;

	bool bInputCombo = false;


	void JumpToNextCombo(const struct FInputActionValue& value);
};
