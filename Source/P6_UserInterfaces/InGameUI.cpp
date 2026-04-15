// Fill out your copyright notice in the Description page of Project Settings.


#include "InGameUI.h"

#include "P6_UserInterfacesGameInstance.h"

void UInGameUI::UpdateValues()
{
	if (Player)
	{
		// We have to use those functions for nice formatting
		
		// SetPercent sets how full a progress bar is (from 0.0 to 1.0)
		HealthBar-> SetPercent (Player->CurrentHealth / Player->MaxHealth);
		StaminaBar->SetPercent(Player->CurrentStamina / Player->MaxStamina);
		PunchBar->SetPercent(Player->CurrentPunchTimer / Player->PunchCooldown);
		
		// FString::FromInt(MaxHealth) converts 100 → "100"
		CurrentHealthText->SetText( FText::FromString (FString::FromInt (Player->CurrentHealth) ) );
		MaxHealthText->SetText( FText::FromString (FString::FromInt(Player->MaxHealth) ) );
		CurrentStaminaText->SetText( FText::FromString (FString::FromInt (Player->CurrentStamina) ) );
		MaxStaminaText->SetText( FText::FromString (FString::FromInt (Player->MaxStamina) ) );
	}
	
	if (GameState)
	{
		PlayerScoreText->SetText(FText::AsNumber(GameState->PlayerScore));
		EnemyScoreText->SetText(FText::AsNumber(GameState->EnemyScore));
	}
}


// This will just make sure that our game state is set so we can use it when updating values.
void UInGameUI::NativeConstruct()
{
	Super::NativeConstruct();
	GameState = Cast<AP6_UserInterfacesGameState>(GetWorld()->GetGameState());
	
	GameInstance = Cast<UP6_UserInterfacesGameInstance>(GetWorld()->GetGameInstance());
	
	if (GameInstance)
	{
		float ScaleFactor = GameInstance->GetUIScale();

		Box1->SetUserSpecifiedScale(ScaleFactor);
		Box2->SetUserSpecifiedScale(ScaleFactor);
		Box3->SetUserSpecifiedScale(ScaleFactor);

	}

}
