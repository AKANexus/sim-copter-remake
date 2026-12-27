#include "UI/SimCopterControllerHelp.h"

namespace SimCopterControllerHelp
{
EStyle DetectStyle(const FString& Identity)
{
	for (const TCHAR* Name : {TEXT("PlayStation"), TEXT("DualShock"), TEXT("DualSense"), TEXT("Sony"),
		TEXT("PS4"), TEXT("PS5"), TEXT("VID_054C"), TEXT("VID:054C")})
		if (Identity.Contains(Name, ESearchCase::IgnoreCase)) return EStyle::PlayStation;
	// XInput translation can conceal the physical brand; use the layout exposed by the driver.
	return EStyle::Xbox;
}

TArray<FPrompt> BuildPrompts(const FState& State)
{
	TArray<FPrompt> Rows;
	const auto Add = [&Rows](const TCHAR* Icon, FString Label) { Rows.Add({Icon, MoveTemp(Label)}); };
	if (State.bExpanded)
	{
		switch (State.Context)
		{
		case EContext::Modifier:
			Add(TEXT("x"), TEXT("Toggle spotlight"));
			Add(TEXT("r3"), TEXT("Release to return to tools"));
			break;
		case EContext::ToolWheel:
			Add(TEXT("ls"), TEXT("Select tool"));
			Add(TEXT("a"), TEXT("Equip"));
			Add(TEXT("horizontal"), TEXT("Left: dispatch"));
			Add(TEXT("b"), TEXT("Close"));
			break;
		case EContext::DispatchWheel:
			Add(TEXT("ls"), TEXT("Select service"));
			Add(TEXT("a"), TEXT("Dispatch"));
			Add(TEXT("x"), TEXT("Recall unit at spotlight"));
			Add(TEXT("horizontal"), TEXT("Passengers / tools"));
			Add(TEXT("b"), TEXT("Close"));
			break;
		case EContext::Passengers:
			if (State.bHasPassengers)
			{
				Add(TEXT("vertical"), TEXT("Select passenger"));
				Add(TEXT("y"), TEXT("Drop passenger"));
			}
			Add(TEXT("horizontal"), TEXT("Right: dispatch"));
			Add(TEXT("b"), TEXT("Close"));
			break;
		case EContext::ConfirmPassenger:
			Add(TEXT("horizontal"), TEXT("Drop / Cancel"));
			Add(TEXT("a"), TEXT("Confirm"));
			Add(TEXT("b"), TEXT("Back"));
			break;
		case EContext::OnFoot:
			Add(TEXT("a"), TEXT("Jump"));
			if (State.bCanBoard) Add(TEXT("y"), TEXT("Enter helicopter"));
			if (State.bCarryingPerson) Add(TEXT("x"), TEXT("Put down passenger"));
			break;
		default:
			if (State.bHasTool)
			{
				Add(TEXT("x"), State.bMegaphone ? FString(TEXT("Broadcast: ")) + State.Message : State.ToolAction);
				if (State.bMegaphone) Add(TEXT("horizontal"), TEXT("Change message"));
				else if (State.bRope) Add(TEXT("vertical"), TEXT("Raise / lower"));
			}
			Add(TEXT("a"), TEXT("Menu"));
			Add(TEXT("lb"), TEXT("Slide left"));
			Add(TEXT("rb"), TEXT("Slide right"));
			if (State.bCanExit) Add(TEXT("y"), TEXT("Exit helicopter"));
			break;
		}
	}
	// Always the final row: collapsing help never hides the way to bring it back.
	Add(TEXT("l3"), State.bExpanded ? TEXT("Hide help") : TEXT("Show help"));
	return Rows;
}
}
