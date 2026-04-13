// Fill out your copyright notice in the Description page of Project Settings.


#include "HitTextUI.h"

void UHitTextUI::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	//  Linearly Interpolate between our Current Location and the Target Location, which makes it smoothly move from start to end
	CurrentLocation = FMath::Lerp(CurrentLocation, TargetLocation, InDeltaTime);
	
	// Same for Opacity, slowly get more and more transparent
	CurrentOpacity = FMath::Lerp(CurrentOpacity, 0, InDeltaTime);
	
	
	HitText->SetOpacity(CurrentOpacity);
	SetPositionInViewport(CurrentLocation);
	
	
	//  check to see if we got close enough to our target location, and if so, we destroy this UI by calling the RemoveFromParent function
	if (FVector2D::Distance(CurrentLocation, TargetLocation) < 5)
	{
		RemoveFromParent();
	}
	
	HitText->SetColorAndOpacity(FLinearColor::MakeRandomColor());
}

void UHitTextUI::NativeConstruct()
{
	Super::NativeConstruct();
}
