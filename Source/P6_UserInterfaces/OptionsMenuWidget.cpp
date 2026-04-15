// Fill out your copyright notice in the Description page of Project Settings.


#include "OptionsMenuWidget.h"

#include "Blueprint/WidgetBlueprintLibrary.h"

// NativeConstruct() is called when a UUserWidget is fully constructed and added to the UI hierarchy
void UOptionsMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (BackButton)
	{
		BackButton->OnClicked.AddDynamic(this, &UOptionsMenuWidget::CloseMenu);
	}
	
	
	// checking we have the valid components we need, and then binding the relevant functions to each one.
	if (ColourCorrectionOnCheckBox)
	{
		ColourCorrectionOnCheckBox->OnCheckStateChanged.AddDynamic(this, &UOptionsMenuWidget::ToggleCorrectionOn);
	}
	
	if (ColourDeficiencySeveritySlider)
	{
		ColourDeficiencySeveritySlider->OnValueChanged.AddDynamic(this, &UOptionsMenuWidget::SeverityUpdate);
	}

	// clear the drop down options, add options: Normal Vision - Deuteranope - Protanope - Tritanope and select the fisrt one as deafult
	if (ColourDeficiencyType)
	{
		ColourDeficiencyType->ClearOptions();

		ColourDeficiencyType->AddOption(TEXT("Normal Vision"));
		ColourDeficiencyType->AddOption(TEXT("Deuteranope"));
		ColourDeficiencyType->AddOption(TEXT("Protanope"));
		ColourDeficiencyType->AddOption(TEXT("Tritanope"));

		ColourDeficiencyType->SetSelectedIndex(0);

		ColourDeficiencyType->OnSelectionChanged.AddDynamic(this, &UOptionsMenuWidget::DeficiencyTypeUpdate);
	}

}

void UOptionsMenuWidget::CloseMenu()
{
	RemoveFromParent();
}

void UOptionsMenuWidget::SeverityUpdate(float Value)
{
	ColourDeficiencySeverity = Value;
	UpdateColourDeficiency();
}

void UOptionsMenuWidget::ToggleCorrectionOn(bool Value)
{
	bCorrectionIsOn = Value;
	UpdateColourDeficiency();
}

void UOptionsMenuWidget::DeficiencyTypeUpdate(FString Value, ESelectInfo::Type NewType)
{
	ColourDeficiencyIndex = ColourDeficiencyType->GetSelectedIndex();
	UpdateColourDeficiency();
}

void UOptionsMenuWidget::UpdateColourDeficiency()
{
	if (bCorrectionIsOn)
	{
		EColorVisionDeficiency VisionDeficiency;
	
		switch (ColourDeficiencyIndex)
		{
		case 0 :
			VisionDeficiency = EColorVisionDeficiency::NormalVision;
			break;
		
		case 1 :
			VisionDeficiency = EColorVisionDeficiency::Deuteranope;
			break;
		
		case 2 :
			VisionDeficiency = EColorVisionDeficiency::Protanope;
			break;
		
		case 3 :
			VisionDeficiency = EColorVisionDeficiency::Tritanope;
			break;
		
		default:
			VisionDeficiency = EColorVisionDeficiency::NormalVision;
			break;
		
		}
	
		// call the WidgetBlueprintLibrary to call the function to set the Colour Deficiency type, severity, and correction toggle
		UWidgetBlueprintLibrary::SetColorVisionDeficiencyType(VisionDeficiency, ColourDeficiencySeverity, bCorrectionIsOn, true);

	}
	
}
