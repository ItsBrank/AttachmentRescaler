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
	std::shared_ptr<int32_t> Enabled;
	std::shared_ptr<float> Scale;

public:
	bool AreGObjectsValid();
	bool AreGNamesValid();
	virtual void onLoad();
	virtual void onUnload();
	void HandleAssetLoader(ActorWrapper caller, void* params, const std::string& functionName);
};