// Copyright Epic Games, Inc. All Rights Reserved.

#include "Ground/SimCopterJamTest.h"

#include "HAL/IConsoleManager.h"

namespace
{
TAutoConsoleVariable<int32> CVarJamTest(
	TEXT("SimCopter.Traffic.JamTest"),
	0,
	TEXT("1 fills the streets round the player with cars and keeps traffic jams from ending on their ")
	TEXT("own; the megaphone and the police still clear them. 0 goes back to normal traffic."),
	ECVF_Default);

TAutoConsoleVariable<int32> CVarJamTestCars(
	TEXT("SimCopter.Traffic.JamTestCars"),
	600,
	TEXT("How many cars SimCopter.Traffic.JamTest keeps round the player. Lower it if the game slows down."),
	ECVF_Default);
}

namespace SimCopterJamTest
{
bool IsOn()
{
	return CVarJamTest.GetValueOnGameThread() != 0;
}

void SetOn(const bool bOn)
{
	CVarJamTest->Set(bOn ? 1 : 0, ECVF_SetByConsole);
}

int32 GetCarCount()
{
	return FMath::Clamp(CVarJamTestCars.GetValueOnGameThread(), 0, MaxCars);
}
}
