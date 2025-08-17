#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Game/TeamInfo.h"
#include "MW/MW_Character.h"
#include "TeamBattleWidget.generated.h"

class UCanvasPanel;
class UImage;
class UBorder;
class UProgressBar;
class USkillBoxWidget;
class UTextBlock;
class UMinimapWidget;
class ATeamBattleGameState;
class UMagneticFieldWidget;
class UButton;
class AVictoryCameraActor;
class APlayerController;
class UCanvasRenderTarget2D;

UCLASS()
class BANGARANG_API UTeamBattleWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
    virtual void BeginDestroy() override;
    void SetSpectatorMode(bool bShow);
    void SetSpectorTargetData(AMW_Character* TargetPlayer);
    void ShowVictoryMessage(const FTeamInfo& TeamInfo);
    void ShowDeathMessage(const FString& memberName, int32 teamID);

    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UMagneticFieldWidget> WBP_MagneticField;

    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UMinimapWidget> WBP_Minimap;

    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UTextBlock> Txt_PlayerNum;
    
    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UProgressBar> HPBar;

    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<USkillBoxWidget> WBP_QSkillBoxWidget;
    
    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<USkillBoxWidget> WBP_ESkillBoxWidget;
    
    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<USkillBoxWidget> WBP_DodgeSkillBoxWidget;

    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UTextBlock> Txt_Mode;
        
    UPROPERTY()
    ATeamBattleGameState* TeamBattleGS;
    
    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UButton> Btn_SpectatePrevious;

    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UButton> Btn_SpectateNext;
    
    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UButton> Btn_FreeSpectator;

    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UBorder> Border_HPBar;
    
    FTimerHandle UpdateUITimerHandle;
    FTimerHandle InitTimerHandle;

    void UpdateMagneticFieldTimeUI(bool bShrinking, float remainingTime, float duration);
    void UpdateTxtPlayerNum(int32 currentPlayerNum, int32 maxPlayerNum);

    void StartTimer(float time);
    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UTextBlock> Txt_TimeToEnd;
    
    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UCanvasPanel> CanvasPanel_Victory;
    
    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UTextBlock> Txt_Winner0;
    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UTextBlock> Txt_Winner1;

    // UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    // TObjectPtr<UImage> Img_Winner0;
    // UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    // TObjectPtr<UImage> Img_Winner1;
    
    UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UTextBlock> Txt_Result;
    
    UPROPERTY()
    float RemainingTime = 10.f;
protected:
    void SetupVictoryCameras(const FTeamInfo& TeamInfo);

private:
    UPROPERTY()
    TObjectPtr<AVictoryCameraActor> VictoryCamera0;

    UPROPERTY()
    TObjectPtr<AVictoryCameraActor> VictoryCamera1;

    UPROPERTY()
    TObjectPtr<APlayerController> TempSecondPC;

    UPROPERTY()
    TObjectPtr<UTextureRenderTarget2D> RenderTarget0;

    UPROPERTY()
    TObjectPtr<UTextureRenderTarget2D> RenderTarget1;

    void SetupRenderTargets();
    
    FTimerHandle TimerHandle;

protected:
    // 스킬&대시 UI 업데이트
    void UpdateDodgeCoolDown();
    void UpdateSkillCoolDown();
};