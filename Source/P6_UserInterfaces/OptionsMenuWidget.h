// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/ComboBoxString.h"
#include "Components/ScaleBox.h"
#include "Components/Slider.h"
#include "Types/SlateEnums.h"
#include "OptionsMenuWidget.generated.h"

/**
 * 
 */
UCLASS()
class P6_USERINTERFACES_API UOptionsMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
public: 
	// adding a back button to return to the previous menu
		UPROPERTY(meta=(BindWidget))
			UButton* BackButton;
		
	// an override for the Widget’s NativeConstruct which is called when we add it to the viewport
		virtual void NativeConstruct() override;
		
		UFUNCTION()
			void CloseMenu();
	
	
	
// Accessibility colour blindness testing 
	
	UPROPERTY(meta=(BindWidget))
		UComboBoxString* ColourDeficiencyType; // a dropdown box (UComboBoxString) to select the colour deficiency type
	
	UPROPERTY(meta=(BindWidget))
		USlider* ColourDeficiencySeveritySlider;	// slider to manage how severe the colour deficiency is
	
	UPROPERTY(meta=(BindWidget))
		UCheckBox* ColourCorrectionOnCheckBox;	// a check box for adding the correction or not
	
	bool bCorrectionIsOn = false;
	int ColourDeficiencyIndex = 0;
	float ColourDeficiencySeverity = 0;

	// UFUNCTIONS to bind all of the input events to  functions to update the variable
	UFUNCTION()
		void SeverityUpdate(float Value);
	
	UFUNCTION()
		void ToggleCorrectionOn(bool Value);
	
	UFUNCTION()
		void DeficiencyTypeUpdate(FString Value, ESelectInfo::Type NewType);
	
	void UpdateColourDeficiency(); // a function to do the colour correction
	
// UI scaling options
	UPROPERTY(meta=(BindWidget))
		USlider* UIScaleSlider;
	
	UPROPERTY(meta=(BindWidget))
		UScaleBox* UIScaleBox;
	
	UFUNCTION()
		void ScaleUI(float Scale);
};
