#include "Blueprint/HealthBarWidget.h"
#include "Components/ProgressBar.h"

void UHealthBarWidget::SetProgressBar(float progress)
{
	if(HealthBar) HealthBar->SetPercent(FMath::Clamp(progress, 0.0f, 1.0f));
}