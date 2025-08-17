#include "UI/LobbyWidget.h"

#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "UI/SessionSlotWidget.h"
#include "UI/TitleScreenWidget.h"

void ULobbyWidget::NativeConstruct()
{
	Super::NativeConstruct();

	WidgetSwitcher->SetActiveWidgetIndex(0);

	// 위젯 전환 처리 등록
	TitleScreenWidget->Btn_GameStart->OnClicked.AddDynamic(this, &ULobbyWidget::ShowStartScreen);
	GI = CastChecked<UBangarangGameInstance>(GetWorld()->GetGameInstance());
}

void ULobbyWidget::ShowTitleScreen()
{
	WidgetSwitcher->SetActiveWidgetIndex(0);
}

void ULobbyWidget::ShowStartScreen()
{
	WidgetSwitcher->SetActiveWidgetIndex(1);
	
	//GI->FindOtherSession(); // 방 찾기
}

