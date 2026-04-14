// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyTextUI.h"

void UEnemyTextUI::UpdateValue()
{
	if (CurrentEnemy)
	{
		// SetPercent sets how full a progress bar is (from 0.0 to 1.0)
		HealthBar-> SetPercent (CurrentEnemy->CurrentHealth / CurrentEnemy->MaxHealth);
		CurrentHealthText->SetText( FText::FromString (FString::FromInt (CurrentEnemy->CurrentHealth) ) );
		MaxHealthText->SetText( FText::FromString (FString::FromInt(CurrentEnemy->MaxHealth) ) );
	}
}
