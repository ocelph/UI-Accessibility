// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "P6_UserInterfacesCharacter.h"
#include "P6_UserInterfacesGameInstance.h"
#include "P6_UserInterfacesGameState.h"
#include "Components/ScaleBox.h"
#include "InGameUI.generated.h"

/**
 * 
 */
UCLASS()
class P6_USERINTERFACES_API UInGameUI : public UUserWidget
{
	GENERATED_BODY()
	
	public:
	// storing references for the player health, stamina & punch cooldown
	
	// BindWidget is a metadata specifier that automatically links a C++ variable to a widget created in a Blueprint.
	//		You must have a Widget Blueprint derived from your C++ class.
	//		Inside that Blueprint, there must be a widget (e.g a Progress Bar) named exactly HealthBar.
	
	UPROPERTY(meta = (BindWidget))
	UProgressBar* HealthBar;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* MaxHealthText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* CurrentHealthText;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* StaminaBar;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* MaxStaminaText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* CurrentStaminaText;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* PunchBar;

	//  reference to P6_UserInterfacesCharacter
	UPROPERTY()
	AP6_UserInterfacesCharacter* Player;

	void UpdateValues();

	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* PlayerScoreText;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* EnemyScoreText;
	
	UPROPERTY()
	AP6_UserInterfacesGameState* GameState;
	
	virtual void NativeConstruct() override;
	
	
	// Scale boxes for UI scaling
	UPROPERTY(meta = (BindWidget))
	UScaleBox* Box1;
	
	UPROPERTY(meta = (BindWidget))
	UScaleBox* Box2;
	
	UPROPERTY(meta = (BindWidget))
	UScaleBox* Box3;
	
	UP6_UserInterfacesGameInstance* GameInstance;

};
