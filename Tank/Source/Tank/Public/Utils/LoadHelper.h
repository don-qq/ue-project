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

	template<typename TClass>
	static UClass* LoadBlueprintClass(TSubclassOf<TClass>& outClass, const TCHAR* path)
	{
		if(!outClass)
		{
			outClass = FLoadHelper::LoadBlueprintClass<TClass>(path);
			if(!outClass)
			{
				outClass = TClass::StaticClass();
			}
		}

		return outClass;
	}

protected:
	template<typename T>
	static T* GetRes(const FString& path)
	{
		T* res = LoadObject<T>(nullptr, *path);
		return res;
	}
};