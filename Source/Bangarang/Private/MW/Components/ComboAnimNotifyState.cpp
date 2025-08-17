// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Components/ComboAnimNotifyState.h"
#include "MW/MW_Character.h"
#include "MW/PlayerAnimInstance.h"
#include "../../../../Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputComponent.h"

void UComboAnimNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin (MeshComp,Animation,TotalDuration,EventReference);
	bInputCombo = false;
	bindingIndex = -1;
	player = Cast<AMW_Character>(MeshComp->GetOwner ());
	if (player)
	{
		animInstance = Cast<UPlayerAnimInstance>(MeshComp->GetAnimInstance ());

		pc = Cast<APlayerController>(player->GetController ());
		input = Cast<UEnhancedInputComponent>(pc->InputComponent);
		if (input)
		{
			input->BindAction(IA_Combo, ETriggerEvent::Started, this,&UComboAnimNotifyState::JumpToNextCombo);
			bindingIndex = input->GetNumActionBindings () -1;
			UE_LOG(LogTemp, Log, TEXT("NotifyState Start"));
			
		}
	}
}

void UComboAnimNotifyState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	//Super::NotifyTick (MeshComp, Animation, FrameDeltaTime, EventReference);
}

void UComboAnimNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd (MeshComp, Animation, EventReference);

	if (player && input)
	{
		input->RemoveActionBinding (bindingIndex);
		bindingIndex = input->GetNumActionBindings() - 1;
	}

	if (bInputCombo)
	{
		//animInstance->SetbCanJumpToNextCombo();
	}

	GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Turquoise, FString::Printf(TEXT("BindingIdx : %d"), bindingIndex));

	

	// 상태 초기화
	bInputCombo = false;
	bindingIndex = -1;
	input = nullptr; // 입력 참조 제거
	player = nullptr; // 플레이어 참조 제거
	animInstance = nullptr; // 애니메이션 인스턴스 참조 제거
}

void UComboAnimNotifyState::JumpToNextCombo(const struct FInputActionValue& value)
{
	if (bInputCombo) return;

	else
	{
		bInputCombo = true;
		UE_LOG(LogTemp, Error, TEXT("Combo Changed True!"));
	}
}
