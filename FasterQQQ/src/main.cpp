void SharedTermination(std::string source) {
	std::uint32_t pid = GetCurrentProcessId();
	auto command = std::format("/pid {} /f /t", pid);
	REX::INFO("Execute termination from {} on PID {}", source, pid);
	ShellExecuteA(nullptr, "open", "taskkill.exe", command.data(), nullptr, SW_HIDE);
}

struct QuitGameConsoleHook {
private:
	using RType = bool;
	static RType NEW(RE::SCRIPT_PARAMETER* param, const char* data, RE::TESObjectREFR* object, RE::TESObjectREFR* container, RE::Script* script, RE::ScriptLocals* locals, float* result, std::uint32_t* offset) {
		RType output = OLD.call<RType>(param, data, object, container, script, locals, result, offset);
		SharedTermination("Console");
		return output;
	}
	static inline SafetyHookInline OLD;
public:
	static void Install() {
		auto target = REL::ID(66878).address();
		OLD = safetyhook::create_inline(target, NEW);
		REX::INFO("Console hook installed");
	}
};

struct QuitGamePapyrusHook {
private:
	using RType = void;
	static RType NEW(RE::BSScript::IVirtualMachine* vm, std::uint64_t stack, void* debug) {
		OLD.call<RType>(vm, stack, debug);
		auto source = std::format("Papyrus:{}", stack);
		SharedTermination(source);
	}
	static inline SafetyHookInline OLD;
public:
	static void Install() {
		auto target = REL::ID(117313).address();
		OLD = safetyhook::create_inline(target, NEW);
		REX::INFO("Papyrus hook installed");
	}
};

void MessageListener(SFSE::MessagingInterface::Message* a_msg) {
	if (a_msg->type == SFSE::MessagingInterface::MessageType::kPostLoad) {
		QuitGameConsoleHook::Install();
		QuitGamePapyrusHook::Install();
	}
}

SFSE_PLUGIN_LOAD(SFSE::LoadInterface* a_sfse) {
	SFSE::Init(a_sfse);
	// info
	auto gameVersion = a_sfse->RuntimeVersion().string(".");
	REX::INFO("Starfield v{}", gameVersion);
	// register
	auto sfseMessaging = SFSE::GetMessagingInterface();
	return sfseMessaging ? sfseMessaging->RegisterListener(MessageListener) : false;
}
