#pragma once
#include "hpp/utility.hpp"

namespace SPN_Config {

	struct ConfigStruct {
		// regular
		RE::NiColor color = { 1.0F, 1.0F, 1.0F };
		float alpha = 1.0F;
		float fontSize = 23.0F;
		std::int32_t anchor = 6;
		ImVec2 position = { 1565.0F, 921.0F };
		float rotation = 3.3F;
		float pitch = 0.0F;
		float yaw = 0.0F;
		float distance = 1500.0F;
		bool aboveUI = false;
		// special
		std::int32_t keyCode = ImGuiKey_None;
	};

	ImFont* targetFont = nullptr;
	static ConfigStruct main = {};
	static ConfigStruct reset = {};
	
	namespace {

		toml::table GetRoot() {
			toml::table result;
			try { result = toml::parse_file(tomlPath); }
			catch (...) { REX::INFO("Config file error"); }
			return result;
		}

		toml::table* GetSection(toml::table& root, std::string_view name) {
			auto section = root[name].as_table();
			if (section) return section;
			toml::table newSection;
			auto [iterator, inserted] = root.insert_or_assign(name, newSection);
			return iterator->second.as_table();
		}

		void InsertValue(toml::table* section, std::string_view name, std::string_view key, auto value) {
			section->insert_or_assign(key, value);
			REX::INFO("Option [{}]{} = {}", name, key, value);
		}

		void AssignValue(toml::table* section, std::string_view name, std::string_view key, auto& value) {
			value = (*section)[key].value_or(value);
			REX::INFO("Option [{}]{} = {}", name, key, value);
		}

	}

	void Save(bool special) {
		REX::INFO("Save config to file / {:X}", special);
		auto root = GetRoot();
		static std::string general = "General";
		if (auto section = GetSection(root, general); section) {
			InsertValue(section, general, "fColorRed", main.color.red);
			InsertValue(section, general, "fColorGreen", main.color.green);
			InsertValue(section, general, "fColorBlue", main.color.blue);
			InsertValue(section, general, "fAlpha", main.alpha);
			InsertValue(section, general, "fFontSize", main.fontSize);
			InsertValue(section, general, "iAnchor", main.anchor);
			InsertValue(section, general, "fPositionX", main.position.x);
			InsertValue(section, general, "fPositionY", main.position.y);
			InsertValue(section, general, "fRotation", main.rotation);
			InsertValue(section, general, "fPitch", main.pitch);
			InsertValue(section, general, "fYaw", main.yaw);
			InsertValue(section, general, "fDistance", main.distance);
			InsertValue(section, general, "bAboveUI", main.aboveUI);
		}
		if (special) {
			static std::string control = "Control";
			if (auto section = GetSection(root, control); section) {
				InsertValue(section, control, "iKeyCode", (std::uint32_t)main.keyCode);
			}
		}
		static auto fmtFlags = toml::toml_formatter::default_flags | toml::format_flags::relaxed_float_precision;
		static auto iosFlags = std::ios::out | std::ios::trunc;
		std::ofstream file(tomlPath, iosFlags);
		if (file) file << toml::toml_formatter(root, fmtFlags);
	}

	void Load(bool special) {
		REX::INFO("Load config from file / {:X}", special);
		auto root = GetRoot();
		static std::string general = "General";
		if (auto section = GetSection(root, general); section) {
			AssignValue(section, general, "fColorRed", main.color.red);
			AssignValue(section, general, "fColorGreen", main.color.green);
			AssignValue(section, general, "fColorBlue", main.color.blue);
			AssignValue(section, general, "fAlpha", main.alpha);
			AssignValue(section, general, "fFontSize", main.fontSize);
			AssignValue(section, general, "iAnchor", main.anchor);
			AssignValue(section, general, "fPositionX", main.position.x);
			AssignValue(section, general, "fPositionY", main.position.y);
			AssignValue(section, general, "fRotation", main.rotation);
			AssignValue(section, general, "fPitch", main.pitch);
			AssignValue(section, general, "fYaw", main.yaw);
			AssignValue(section, general, "fDistance", main.distance);
			AssignValue(section, general, "bAboveUI", main.aboveUI);
		}
		if (special) {
			static std::string control = "Control";
			if (auto section = GetSection(root, control); section) {
				AssignValue(section, control, "iKeyCode", main.keyCode);
			}
		}
	}

	void Reset(bool special) {
		REX::INFO("Reset config to initial / {:X}", special);
		main.color = reset.color;
		main.alpha = reset.alpha;
		main.fontSize = reset.fontSize;
		main.anchor = reset.anchor;
		main.position = reset.position;
		main.rotation = reset.rotation;
		main.pitch = reset.pitch;
		main.yaw = reset.yaw;
		main.distance = reset.distance;
		main.aboveUI = reset.aboveUI;
		if (special) {
			main.keyCode = reset.keyCode;
		}
	}

	void Launch() {
		Load(true);
		reset = main;
	}

}
