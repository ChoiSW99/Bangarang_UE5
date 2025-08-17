// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/MinimapComponent.h"

#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"

// Sets default values for this component's properties
UMinimapComponent::UMinimapComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UMinimapComponent::InitializeMinimap(USceneCaptureComponent2D* InSceneCaptureComp)
{
	SceneCaptureComp = InSceneCaptureComp;
	
	MiniMapRenderTarget = NewObject<UTextureRenderTarget2D>(this);
	if (!MiniMapRenderTarget) return;
	MiniMapRenderTarget->InitAutoFormat(Width, Height); // 해상도 설정
	MiniMapRenderTarget->RenderTargetFormat = ETextureRenderTargetFormat::RTF_RGBA8; // 포맷 설정
	MiniMapRenderTarget->ClearColor = FLinearColor::Black; // 배경색 설정
	MiniMapRenderTarget->UpdateResourceImmediate();

	// SceneCaptureComponent 설정
	SceneCaptureComp->ShowFlags.SetVolumetricFog(false);
	SceneCaptureComp->TextureTarget = MiniMapRenderTarget; // RenderTarget 연결
	SceneCaptureComp->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR; // 캡처 소스 설정
	SceneCaptureComp->ProjectionType = ECameraProjectionMode::Orthographic; // 직교 투영 설정 (필요 시)
	SceneCaptureComp->OrthoWidth = Width; // 직교 뷰 크기 설정
	SceneCaptureComp->bCaptureEveryFrame = true; // 매 프레임 캡처
}



