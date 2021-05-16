#include "AttachmentRescaler.hpp"

/*
# =================================================================================================== #
# Warning: This plugin requires the RLSDK, you will not be able to compile the plugin without it!
# =================================================================================================== #
*/

BAKKESMOD_PLUGIN(AttachmentRescaler, "BranK's Attachment Rescaler", "1.0", PERMISSION_ALL)

bool AttachmentRescaler::AreGObjectsValid()
{
	if (UObject::GObjObjects()->Num() > 0 && UObject::GObjObjects()->Max() > UObject::GObjObjects()->Num())
	{
		if (UObject::GObjObjects()->At(0)->GetFullName() == "Class Core.Config_ORS")
		{
			return true;
		}
	}

	return false;
}

bool AttachmentRescaler::AreGNamesValid()
{
	if (FName::Names()->Num() > 0 && FName::Names()->Max() > FName::Names()->Num())
	{
		if (FName(0).ToString() == "None")
		{
			return true;
		}
	}

	return false;
}

void AttachmentRescaler::onLoad()
{
	GObjects = reinterpret_cast<TArray<UObject*>*>(Utils::FindPattern(GetModuleHandleA("RocketLeague.exe"), GObjects_Pattern, GObjects_Mask));
	GNames = reinterpret_cast<TArray<FNameEntry*>*>(Utils::FindPattern(GetModuleHandleA("RocketLeague.exe"), GNames_Pattern, GNames_Mask));

	if (AreGObjectsValid() && AreGNamesValid())
	{
		Enabled = std::make_shared<int32_t>(0);
		Scale = std::make_shared<float>(1.f);

		cvarManager->registerCvar("rescaler_enabled", "0", "Enable/disable Attachment Rescaler.", true, true, 0, true, 1).bindTo(Enabled);
		cvarManager->registerCvar("rescaler_multiplier", "1", "The amount you want scale toppers/antenna scales.", true, true, 1.f, true, 100.f).bindTo(Scale);

		gameWrapper->HookEventWithCaller<ActorWrapper>("Function TAGame.ProductLoader_TA.HandleAssetLoaded", std::bind(&AttachmentRescaler::HandleAssetLoader, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
	}
	else
	{
		cvarManager->log("(onLoad) Error: RLSDK classes are wrong, please contact ItsBranK if he doesn't already know!");
	}
}

void AttachmentRescaler::onUnload()
{
	gameWrapper->UnhookEvent("Function TAGame.ProductLoader_TA.HandleAssetLoaded");
}

void AttachmentRescaler::HandleAssetLoader(ActorWrapper caller, void* params, const std::string& functionName)
{
	if (params)
	{
		if (*Enabled && *Scale > 1.f)
		{
			FAssetLoadResult* loadResult = reinterpret_cast<FAssetLoadResult*>(params);

			if (loadResult->Asset && loadResult->Asset->IsA(UProductAsset_Attachment_TA::StaticClass()))
			{
				UProductAsset_Attachment_TA* attachment = reinterpret_cast<UProductAsset_Attachment_TA*>(loadResult->Asset);

				for (FProductAttachment& prodAttachment : attachment->Attachments)
				{
					prodAttachment.Scale = *Scale;
				}
			}
		}
	}
}