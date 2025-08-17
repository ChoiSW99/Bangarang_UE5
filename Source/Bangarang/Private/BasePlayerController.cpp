#include "BasePlayerController.h"

#include "Bangarang.h"
#include "Blueprint/UserWidget.h"

void ABasePlayerController::ShowCurrentMainWidget()
{
	PRINTLOG_CSW(Warning, TEXT("ShowCurrentMainWidget - Begin"));
	if (!WidgetClass)
	{
		PRINTLOG_CSW(Error, TEXT("!WidgetClass"));
		return;
	}
	
	if (CurrentMainWidget)
		CurrentMainWidget->RemoveFromParent();
	
	CurrentMainWidget = CreateWidget<UUserWidget>(this, WidgetClass);
	if (!CurrentMainWidget)
	{
		PRINTLOG_CSW(Error, TEXT("!CurrentMainWidget"));
		return;
	}
	CurrentMainWidget->AddToViewport();
	OnWidgetCreated();

	PRINTLOG_CSW(Warning, TEXT("ShowCurrentMainWidget - End"));
}

void ABasePlayerController::OnWidgetCreated()
{
	PRINTLOG_CSW(Warning, TEXT("OnWidgetCreated"));
}
