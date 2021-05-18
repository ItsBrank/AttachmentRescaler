#include "AttachmentRescaler.hpp"

/*
# =================================================================================================== #
# Warning: This plugin requires the RLSDK, you will not be able to compile the plugin without it!
# =================================================================================================== #
*/

BAKKESMOD_PLUGIN(AttachmentRescaler, "ItsBranK's Attachment Rescaler", "1.0", PLUGINTYPE_THREADED)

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

bool AttachmentRescaler::LoadClasses()
{
	UGameData_TA* gameData = Utils::GetDefaultInstanceOf<UGameData_TA>();

	if (gameData && gameData->HatSlot && gameData->AntennaSlot)
	{
		TopperSlot = gameData->HatSlot->SlotIndex;
		AntennaSlot = gameData->AntennaSlot->SlotIndex;

		ClassesSafe = true;
	}
	else
	{
		ClassesSafe = false;
	}

	return ClassesSafe;
}

void AttachmentRescaler::onLoad()
{
	GObjects = reinterpret_cast<TArray<UObject*>*>(Utils::FindPattern(GetModuleHandleA("RocketLeague.exe"), GObjects_Pattern, GObjects_Mask));
	GNames = reinterpret_cast<TArray<FNameEntry*>*>(Utils::FindPattern(GetModuleHandleA("RocketLeague.exe"), GNames_Pattern, GNames_Mask));

	if (AreGObjectsValid() && AreGNamesValid())
	{
		if (LoadClasses())
		{
			Enabled = std::make_shared<int32_t>(0);
			TopperScale = std::make_shared<float>(1.f);
			AntennaScale = std::make_shared<float>(1.f);

			cvarManager->registerCvar("rescaler_enabled", "0", "Enable/disable Attachment Rescaler.", true, true, 0, true, 1).bindTo(Enabled);
			cvarManager->registerCvar("rescaler_topper_scale", "1", "The amount you want scale toppers.", true, true, 1.f, true, 100.f).bindTo(TopperScale);
			cvarManager->registerCvar("rescaler_antenna_scale", "1", "The amount you want scale antennas.", true, true, 1.f, true, 100.f).bindTo(AntennaScale);

			gameWrapper->HookEventWithCaller<ActorWrapper>("Function TAGame.ProductLoader_TA.HandleAssetLoaded", std::bind(&AttachmentRescaler::HandleAssetLoaded, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
		}
		else
		{
			cvarManager->log("(onLoad) Error: RLSDK instances are wrong, please contact ItsBranK if he doesn't already know!");
		}
	}
	else
	{
		cvarManager->log("(onLoad) Error: RLSDK classes are wrong, please contact ItsBranK if he doesn't already know!");
	}
}

void AttachmentRescaler::onUnload()
{
	std::vector<UProductAsset_Attachment_TA*> attachments = Utils::GetAllInstancesOf<UProductAsset_Attachment_TA>();

	for (UProductAsset_Attachment_TA* attachment : attachments)
	{
		if (attachment)
		{
			for (FProductAttachment& prodAttachment : attachment->Attachments)
			{
				prodAttachment.Scale = 1.f;
			}
		}
	}

	gameWrapper->UnhookEvent("Function TAGame.ProductLoader_TA.HandleAssetLoaded");
}

void AttachmentRescaler::HandleAssetLoaded(ActorWrapper caller, void* params, const std::string& functionName)
{
	if (ClassesSafe)
	{
		if (params)
		{
			if (*Enabled && (*TopperScale > 1.f || *AntennaScale > 1.f))
			{
				FAssetLoadResult* loadResult = reinterpret_cast<FAssetLoadResult*>(params);

				if (loadResult->Asset && loadResult->Asset->IsA(UProductAsset_Attachment_TA::StaticClass()))
				{
					UProduct_TA* product = loadResult->Asset->GetProduct();

					if (product)
					{
						UProductAsset_Attachment_TA* attachment = reinterpret_cast<UProductAsset_Attachment_TA*>(loadResult->Asset);
	
						if (product->Slot->SlotIndex == TopperSlot)
						{
							for (FProductAttachment& prodAttachment : attachment->Attachments)
							{
								prodAttachment.Scale = *TopperScale;
							}
						}
						else if (product->Slot->SlotIndex == AntennaSlot)
						{
							for (FProductAttachment& prodAttachment : attachment->Attachments)
							{
								prodAttachment.Scale = *AntennaScale;
							}
						}
					}
				}
			}
		}
	}
}