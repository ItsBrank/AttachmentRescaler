#pragma once
#pragma comment(lib, "pluginsdk.lib")
#include "bakkesmod/plugin/bakkesmodplugin.h"
#include "RLSDK/Utils.hpp"

/*
# =================================================================================================== #
# Warning: This plugin requires the RLSDK, you will not be able to compile the plugin without it!
# =================================================================================================== #
*/

class AttachmentRescaler : public BakkesMod::Plugin::BakkesModPlugin
{
private:
	bool ClassesSafe = false;
	int32_t TopperSlot = -1;
	int32_t AntennaSlot = -1;

private:
	std::shared_ptr<int32_t> Enabled;
	std::shared_ptr<float> TopperScale;
	std::shared_ptr<float> AntennaScale;

public:
	bool AreGObjectsValid();
	bool AreGNamesValid();
	bool LoadClasses();
	virtual void onLoad();
	virtual void onUnload();
	void RescaleAttachment(class UProductAsset_Attachment_TA* productAttachment, const float topperScale, const float antennaScale);
	void HandleAssetLoaded(ActorWrapper caller, void* params, const std::string& functionName);
};