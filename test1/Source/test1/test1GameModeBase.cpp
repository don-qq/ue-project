#include "test1GameModeBase.h"

Atest1GameModeBase::Atest1GameModeBase()
	: mCurrentScore(0)
{}

void Atest1GameModeBase::AddScore()
{
	mCurrentScore += 1;
}

void Atest1GameModeBase::ResetScore()
{
	mCurrentScore = 0;
}