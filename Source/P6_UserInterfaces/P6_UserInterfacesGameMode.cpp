// Copyright Epic Games, Inc. All Rights Reserved.

#include "P6_UserInterfacesGameMode.h"

AP6_UserInterfacesGameMode::AP6_UserInterfacesGameMode()
{
	// stub
}

void AP6_UserInterfacesGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorld()->GetFirstPlayerController()->SetInputMode(FInputModeGameOnly());
	
	//  so that when we enter our game level, we can play as normal
	GetWorld()->GetFirstPlayerController()->SetShowMouseCursor(false);
}
