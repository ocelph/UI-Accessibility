// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "HitTextUI.generated.h"

/**
 * 
 */
UCLASS()
class P6_USERINTERFACES_API UHitTextUI : public UUserWidget
{
	GENERATED_BODY()
	
	public: 
		UPROPERTY(meta = (BindWidget))
		UTextBlock* HitText;

		UPROPERTY(EditAnywhere)
		TArray<FString> WordList;	// an array of words so we can randomise them

		// TargetLocation which is where we want our text to float to on the screen (will make it go upwards)
		UPROPERTY(EditAnywhere)
		FVector2D TargetLocation = FVector2D(0,-200);

		FVector2D CurrentLocation;
		float CurrentOpacity = 1;
		
		virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
		virtual void NativeConstruct() override;

};

