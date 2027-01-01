#include "hpp/hooks.hpp"

SFSE_PLUGIN_LOAD(const SFSE::LoadInterface* a_sfse) {
	SFSE::Init(a_sfse, {
		.trampoline = true,
		.trampolineSize = 32
	});
	DEM_Hooks::InstallPresentHooks();
	return true;
}
