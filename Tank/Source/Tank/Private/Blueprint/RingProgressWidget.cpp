#include "Blueprint/RingProgressWidget.h"
#include "Components/Image.h"
#include "Materials/MaterialInstanceDynamic.h"

void URingProgressWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if(RingImage != nullptr)
	{
		UMaterialInterface* BaseMat = Cast<UMaterialInterface>(RingImage->Brush.GetResourceObject());
		if(BaseMat != nullptr)
		{
			RingMID = UMaterialInstanceDynamic::Create(BaseMat, this);
			RingImage->SetBrushFromMaterial(RingMID);
		}
	}
}

void URingProgressWidget::SetProgress(float progress)
{
	if(RingMID == nullptr) return;

	float Clamped = FMath::Clamp(progress, 0.0f, 1.0f);
	RingMID->SetScalarParameterValue(FName("Progress"), Clamped);
}