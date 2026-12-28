#pragma once
#include "CoreMinimal.h"
#include "UObject/SoftObjectPath.h"

class FLoadHelper 
{
public:
	template<typename T>
	static UClass* LoadBlueprintClass(const TCHAR* path)
	{
		UClass* res = LoadClass<T>(nullptr, path);
		return res;
	}

protected:
	template<typename T>
	static T* GetRes(const FString& path)
	{
		T* res = LoadObject<T>(nullptr, *path);
		return res;
	}
};