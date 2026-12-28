#pragma once
#include "CoreMinimal.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "Delegates/DelegateCombinations.h"

class FTimeTool
{
public:
	template<typename TCallable>
	static void TimeOut(UWorld* world, float delay, TCallable&& callback, FTimerHandle* outHandle = nullptr)
	{
		if (world == nullptr) return;

		FTimerHandle handle;
		FTimerDelegate func = FTimerDelegate::CreateLambda(Forward<TCallable>(callback));
		if(func.IsBound() == false) return;

		world->GetTimerManager().SetTimer(handle, func, delay, false);

		if (outHandle != nullptr) *outHandle = handle;
	}
};