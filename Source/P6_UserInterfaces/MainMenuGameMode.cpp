// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuGameMode.h"
#include "Blueprint/UserWidget.h"

void AMainMenuGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	if (MainMenuClass)
	{
		UUserWidget * MainMenu = Cast<UUserWidget>(CreateWidget(GetGameInstance(), MainMenuClass));

		//  set the Input Mode to only be UI
		GetWorld()->GetFirstPlayerController()->SetInputMode(FInputModeUIOnly());

		// so that we can select start, options or quit
		GetWorld()->GetFirstPlayerController()->SetShowMouseCursor(true);
		MainMenu->AddToViewport();
	}
}
