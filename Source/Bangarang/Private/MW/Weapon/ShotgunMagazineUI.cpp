// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Weapon/ShotgunMagazineUI.h"
#include "Components/TextBlock.h"

void UShotgunMagazineUI::UpdateMagazine(int num)
{
	txt_Magazine->SetText (FText::AsNumber (num));
	UpdateColor (num);
}

void UShotgunMagazineUI::UpdateColor(int num)
{
	switch (num)
	{
		case 3:
		{
			txt_Magazine->SetColorAndOpacity (FColor::Yellow);
			break;
		}
		case 2:
		{
			txt_Magazine->SetColorAndOpacity(FColor(255, 95, 0));
			break;
		}
		case 1:
		{
			txt_Magazine->SetColorAndOpacity (FColor::Red);
			break;
		}
		case 0:
		{
			txt_Magazine->SetColorAndOpacity (FColor::Black);
			break;
		}
		default:
		{
			txt_Magazine->SetColorAndOpacity(FColor::White);
			break;
		}
	}
}
