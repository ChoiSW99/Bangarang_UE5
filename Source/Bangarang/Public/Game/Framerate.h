#pragma once

UENUM(BlueprintType)
enum class EFramerate : uint8
{
	FPS_30,
	FPS_48,
	FPS_60,
	FPS_120,
	FPS_Uncapped
};

class FFramerateUtils
{
public:
	static int EnumToValue(const EFramerate& inFramerate)
	{
		switch (inFramerate)
		{
			case EFramerate::FPS_30: return 30;
			case EFramerate::FPS_48: return 48;
			case EFramerate::FPS_60: return 60;
			case EFramerate::FPS_120: return 120;
			default: return 0;
		}
	}

	static FString EnumToString(const EFramerate& inFramerate)
	{
		const int value = EnumToValue(inFramerate);

		return value > 0
			? FString::Printf(TEXT("%d FPS"), value)
			: FString::Printf(TEXT("Uncapped"));
	}
};