#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RingProgressWidget.generated.h"

UCLASS()
class URingProgressWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	void SetProgress(float progress);

private:
	UPROPERTY(meta=(BindWidget))
	class UImage* RingImage;

	UPROPERTY()
	class UMaterialInstanceDynamic* RingMID;
};

