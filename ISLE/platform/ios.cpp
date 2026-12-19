#include "platform.h"

#include "../ios/config.h"
#include "../ios/filepicker.h"

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_stdinc.h>

class IOSPlatform : public IslePlatform {
public:
	char* GetPrefPath() override
	{
		const char* documents = SDL_GetUserFolder(SDL_FOLDER_DOCUMENTS);
		return documents ? SDL_strdup(documents) : NULL;
	}

	void WriteDefaultConfig(_dictionary_* p_dictionary) override { IOS_SetupDefaultConfigOverrides(p_dictionary); }

	void ApplyConfig(_dictionary_* p_dictionary) override { IOS_SetupDefaultConfigOverrides(p_dictionary); }

	bool TryImportGameFiles(SDL_Window* p_window, const char* p_iniPath, char** p_hdPath) override
	{
		return IOS_TryImportGameFiles(p_window, *p_hdPath);
	}
};

IslePlatform* Platform()
{
	static IOSPlatform g_platform;
	return &g_platform;
}
