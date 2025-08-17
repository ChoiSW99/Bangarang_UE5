// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/MinimapWidget.h"

#include "Components/Image.h"
#include "Engine/TextureRenderTarget2D.h"

void UMinimapWidget::SetupMinimap(UTextureRenderTarget2D* renderTarget)
{
	FSlateBrush NewBrush;
	NewBrush.SetResourceObject(renderTarget); // RenderTarget을 브러시로 설정
	NewBrush.ImageSize = FVector2D(1920, 1080); // 이미지 크기 설정
	Img_Minimap->SetBrush(NewBrush); // UImage에 브러시 적용
}
