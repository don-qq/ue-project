#pragma once
#include "CoreMinimal.h"

class FDebugTool
{
public:
	template <typename FmtType, typename... Args>
	static typename TEnableIf<TIsArrayOrRefOfType<FmtType, TCHAR>::Value, void>::Type
	Print(const FmtType& format, Args&&... args)
	{
		FString text = FString::Printf(format, Forward<Args>(args)...);
		UE_LOG(LogTemp, Warning, TEXT("%s"), *text);
	}

	static void PrintTransform(const TCHAR* name, FTransform transform);
	static void PrintVector(const TCHAR* name, FVector vector);
	static void PrintRotator(const TCHAR* name, FRotator rotator);
};