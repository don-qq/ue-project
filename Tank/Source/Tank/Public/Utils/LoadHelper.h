#pragma once
#include "CoreMinimal.h"
#include "UObject/SoftObjectPath.h"

class FLoadHelper 
{
protected:
	template<typename T>
	static T* GetRes(const FString& path)
	{
		static T* res = LoadObject<T>(nullptr, *path);
		return res;
	}
};