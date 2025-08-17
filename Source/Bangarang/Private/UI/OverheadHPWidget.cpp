// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/OverheadHPWidget.h"

#include "Bangarang.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/WidgetComponent.h"
#include "UI/HPDividerWidget.h"
#include "MW/Weapon/ShotgunMagazineUI.h"

UOverheadHPWidget::UOverheadHPWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	ConstructorHelpers::FClassFinder<UHPDividerWidget> tempWidget (TEXT("/Game/SW/WBP/WBP_HPDividerWidget.WBP_HPDividerWidget_C"));
	if (tempWidget.Succeeded())
	{
		HPDividerWidgetClass = tempWidget.Class; 
	}
}

bool UOverheadHPWidget::Initialize()
{
    Super::Initialize ();
    WBP_ShotgunMagazineUI->SetVisibility (ESlateVisibility::Hidden);

    return true;
}

void UOverheadHPWidget::InitializeDivider(UStatusComponent* StatusComp)
{
    StatusComponentRef = StatusComp;
    if (!StatusComponentRef)
    {
        UE_LOG(LogTemp, Error, TEXT("InitializeDivider: StatusComponentRef is nullptr"));
        return;
    }
    if (!HealthBar)
    {
        UE_LOG(LogTemp, Error, TEXT("InitializeDivider: HealthBar is nullptr"));
        return;
    }
    if (!GetWorld())
    {
        UE_LOG(LogTemp, Error, TEXT("InitializeDivider: World is nullptr"));
        return;
    }

    GetWorld()->GetTimerManager().SetTimerForNextTick([this]()
    {
        if (!IsValid(this) || !GetWorld())
        {
            UE_LOG(LogTemp, Error, TEXT("InitializeDivider: Widget or World is invalid"));
            return;
        }
        if (!HealthBar)
        {
            UE_LOG(LogTemp, Error, TEXT("InitializeDivider: HealthBar is nullptr in callback"));
            return;
        }
        if (!StatusComponentRef)
        {
            UE_LOG(LogTemp, Error, TEXT("InitializeDivider: StatusComponentRef is nullptr in callback"));
            return;
        }

        const FVector2D Size = HealthBar->GetCachedGeometry().GetLocalSize();

        if (Size.X > 0.f)
        {
            const float maxHealth = StatusComponentRef->GetMaxHealth();
            UpdateDivider(maxHealth, DivideAmount);
        }
        else
        {
            // 재시도 횟수 제한
            static int32 RetryCount = 0;
            if (RetryCount < 5) // 최대 5번 재시도
            {
                RetryCount++;
                UE_LOG(LogTemp, Warning, TEXT("InitializeDivider: HealthBar size is zero, retrying... (Attempt %d)"), RetryCount);
                GetWorld()->GetTimerManager().SetTimerForNextTick([this]()
                {
                    InitializeDivider(StatusComponentRef);
                });
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("InitializeDivider: Max retries reached, aborting"));
            }
        }
    });
}
void UOverheadHPWidget::UpdatePlayerName(FText newName)
{
	PRINTLOG_CSW(Warning, TEXT("UpdatePlayerName for %s"), *newName.ToString());
	Txt_PlayerName->SetText(newName);
}

void UOverheadHPWidget::UpdateHP(float health, float maxHealth)
{
	PRINTLOG_CSW(Warning, TEXT("Update HP"));
	HealthBar->SetPercent(health/maxHealth);
}

void UOverheadHPWidget::InitializeColor(FLinearColor Color)
{
	PRINTLOG_CSW(Warning, TEXT("InitializeColor"));
	HealthBar->SetFillColorAndOpacity(Color);
}

/*
bool UOverheadHPWidget::UpdateDivider(float maxHealth, float dividerAmount)
{
	PRINTLOG_CSW(Warning, TEXT("UpdateDivider"));

	if (!HPDividerWidgetClass || !HealthBar || !HorizontalBox_Divider)
	{
		PRINTLOG_CSW(Error, TEXT("Required UI references are nullptr."));
		return false;
	}

	HorizontalBox_Divider->ClearChildren();

	int32 dividerCount = FMath::FloorToInt(maxHealth / dividerAmount);
	if (dividerCount <= 0)
		return false;
	
	const float totalWidth = HealthBar->GetCachedGeometry().GetLocalSize().X;
	PRINTLOG_CSW(Warning, TEXT("totalWidth = %f"), totalWidth);
	float lineWidth = 1.f;
	float thickLineWidth = 3.f;
	const float minSpacing = 0.0f;

	// spacing: 총 여유 공간에서 divider 너비 빼고 나머지를 나눈 값
	int32 thickLineCount = dividerCount/5;
	float spacing = (totalWidth - ((dividerCount-thickLineCount) * lineWidth) - (thickLineCount * thickLineWidth)) / (dividerCount > 1 ? dividerCount : 1);
	spacing = FMath::Max(spacing, minSpacing);

	PRINTLOG_CSW(Warning, TEXT("DividerCount = %d, spacing = %.2f"), dividerCount, spacing);

	for (int32 i = 0; i < dividerCount; i++)
	{
		auto newHPDivider = CreateWidget<UHPDividerWidget>(GetWorld(), HPDividerWidgetClass);
		if (!newHPDivider)
		{
			PRINTLOG_CSW(Error, TEXT("HP Divider creation failed"));
			return false;
		}

		UHorizontalBoxSlot* newSlot = HorizontalBox_Divider->AddChildToHorizontalBox(newHPDivider);
		newSlot->SetSize(FSlateChildSize(ESlateSizeRule::Automatic));  // 고정 크기 (Set Fixed Width(lineWidth)로 설정됨)
		newSlot->SetPadding(FMargin(spacing, 0.f, 0.f, 0.f)); // left padding

		if ((i+1)%5 == 0)
		{
			newHPDivider->SetFixedWidth(thickLineWidth);
		}
		else
		{
			newHPDivider->SetFixedWidth(lineWidth);
		}
	}

	return true;
}
*/
bool UOverheadHPWidget::UpdateDivider(float maxHealth, float dividerAmount)
{
    PRINTLOG_CSW(Warning, TEXT("UpdateDivider: maxHealth=%.2f, dividerAmount=%.2f"), maxHealth, dividerAmount);

    if (!HPDividerWidgetClass || !HealthBar || !HorizontalBox_Divider)
    {
        // UE_LOG(LogTemp, Error, TEXT("UpdateDivider: Required UI references are nullptr. HPDividerWidgetClass=%p, HealthBar=%p, HorizontalBox_Divider=%p"),
        //        HPDividerWidgetClass, HealthBar, HorizontalBox_Divider);
        return false;
    }

    const float totalWidth = HealthBar->GetCachedGeometry().GetLocalSize().X;
    if (totalWidth <= 0.f)
    {
        UE_LOG(LogTemp, Warning, TEXT("UpdateDivider: HealthBar size is invalid, retrying..."));
        GetWorld()->GetTimerManager().SetTimerForNextTick([this, maxHealth, dividerAmount]()
        {
            UpdateDivider(maxHealth, dividerAmount);
        });
        return false;
    }

    HorizontalBox_Divider->ClearChildren();

    int32 dividerCount = FMath::FloorToInt(maxHealth / dividerAmount);
    if (dividerCount <= 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("UpdateDivider: Invalid divider count (%d)"), dividerCount);
        return false;
    }

    float lineWidth = 1.f;
    float thickLineWidth = 3.f;
    const float minSpacing = 0.0f;

    int32 thickLineCount = dividerCount / 5;
    float spacing = (totalWidth - ((dividerCount - thickLineCount) * lineWidth) - (thickLineCount * thickLineWidth)) / (dividerCount > 1 ? dividerCount : 1);
    spacing = FMath::Max(spacing, minSpacing);

    PRINTLOG_CSW(Warning, TEXT("DividerCount=%d, spacing=%.2f, totalWidth=%.2f"), dividerCount, spacing, totalWidth);

    for (int32 i = 0; i < dividerCount; i++)
    {
        UHPDividerWidget* newHPDivider = CreateWidget<UHPDividerWidget>(GetWorld(), HPDividerWidgetClass);
        if (!newHPDivider)
        {
            UE_LOG(LogTemp, Error, TEXT("HP Divider creation failed at index %d"), i);
            continue;
        }

        UHorizontalBoxSlot* newSlot = HorizontalBox_Divider->AddChildToHorizontalBox(newHPDivider);
        if (!newSlot)
        {
            UE_LOG(LogTemp, Error, TEXT("Failed to add HP Divider to HorizontalBox at index %d"), i);
            continue;
        }

        newSlot->SetSize(FSlateChildSize(ESlateSizeRule::Automatic));
        newSlot->SetPadding(FMargin(spacing, 0.f, 0.f, 0.f));

        if ((i + 1) % 5 == 0)
        {
            newHPDivider->SetFixedWidth(thickLineWidth);
        }
        else
        {
            newHPDivider->SetFixedWidth(lineWidth);
        }
    }

    return true;
}

void UOverheadHPWidget::BeginDestroy()
{
	if (GetWorld() && IsValid(GetWorld()))
	{
		GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
	}

	Super::BeginDestroy();
}

void UOverheadHPWidget::UpdateMagazineAndColor(int num)
{
    WBP_ShotgunMagazineUI->UpdateMagazine (num);
}

void UOverheadHPWidget::SetMagazinUIVisibility(bool visible)
{
    if (visible == true)
    {
        WBP_ShotgunMagazineUI->SetVisibility (ESlateVisibility::Visible);
    }
    else
    {
        WBP_ShotgunMagazineUI->SetVisibility (ESlateVisibility::Hidden);
    }
}
