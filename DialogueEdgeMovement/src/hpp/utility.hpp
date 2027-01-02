#include "hpp/data.hpp"

namespace DEM_Utility {

	std::uintptr_t GetSwapChainVTable() {
		static std::uintptr_t result = 0;
		auto hwnd = CreateWindowA("STATIC", "Dummy", WS_OVERLAPPED, 0, 0, 100, 100, 0, 0, 0, 0);
		{
			// smarts
			ComPtr<ID3D12Device> device;
			ComPtr<ID3D12CommandQueue> queue;
			ComPtr<IDXGIFactory4> factory;
			ComPtr<IDXGISwapChain1> swapChain;
			// setup
			D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device));
			D3D12_COMMAND_QUEUE_DESC queueDesc = {};
			device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&queue));
			CreateDXGIFactory1(IID_PPV_ARGS(&factory));
			DXGI_SWAP_CHAIN_DESC1 swapChainDesc = {};
			swapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			swapChainDesc.SampleDesc.Count = 1;
			swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
			swapChainDesc.BufferCount = 2;
			swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
			factory->CreateSwapChainForHwnd(queue.Get(), hwnd, &swapChainDesc, nullptr, nullptr, &swapChain);
			// table
			result = *(std::uintptr_t*)swapChain.Get();
		} // destroy smarts here
		DestroyWindow(hwnd);
		return result;
	}

	bool FirstPerson() {
		// define
		float result = 0.0F;
		std::uint8_t data[120] = {};
		// relocate
		using type = void(*)(std::uint8_t*, std::size_t, std::size_t, float*);
		static REL::Relocation<type> function{ REL::ID(65218) };
		// execute
		function(data, 0, 0, &result);
		return (result != 0.0F);
	}

	bool DialogueCamera() {
		if (static auto prefs = RE::INIPrefSettingCollection::GetSingleton(); prefs)
			if (static auto setting = prefs->GetSetting("bDialogueEnable:Interface"); setting)
				return setting->GetBool();
		return false;
	}

	float MouseSensitivity() {
		if (static auto prefs = RE::INIPrefSettingCollection::GetSingleton(); prefs)
			if (static auto setting = prefs->GetSetting("fMouseHeadingSensitivity:Controls"); setting)
				return setting->GetFloat();
		return 0.0F;
	}

	template <typename T>
	T* GetMember(const void* base, std::ptrdiff_t offset) {
		auto address = std::uintptr_t(base) + offset;
		REL::Relocation<T*> reloc{ address };
		return reloc.get();
	}

	namespace CursorMenu {

		LPCSTR menuName = "CursorMenu";
		std::uint32_t offsetA = 0xCD;
		std::uint32_t offsetB = 0xCE;

		bool GET() {
			if (static auto ui = RE::UI::GetSingleton(); ui) {
				if (auto menu = ui->GetMenu(menuName).get(); menu) {
					auto ptrA = GetMember<bool>(menu, offsetA);
					auto ptrB = GetMember<bool>(menu, offsetB);
					return (*ptrA && *ptrB);
				}
			}
			return false;
		}
		
		void SET(bool arg) {
			if (static auto ui = RE::UI::GetSingleton(); ui) {
				if (auto menu = ui->GetMenu(menuName).get(); menu) {
					auto ptrA = GetMember<bool>(menu, offsetA);
					auto ptrB = GetMember<bool>(menu, offsetB);
					*ptrA = *ptrB = arg;
				}
			}
		}

	}

	bool CanBeUpdated() {
		static auto data = REL::Relocation<bool*>(REL::ID(883582)).get();
		if (*data) {
			static auto ui = RE::UI::GetSingleton();
			static auto main = RE::Main::GetSingleton();
			if (ui && main) {
				auto cursor = ui->IsMenuOpen("CursorMenu");
				auto dialogue = ui->IsMenuOpen("DialogueMenu");
				if (cursor && dialogue) {
					bool firstPerson = FirstPerson();
					bool notPaused = !main->isGameMenuPaused;
					bool noDialogueCamera = !DialogueCamera();
					return (firstPerson && notPaused && noDialogueCamera);
				}
			}
		}
		return false;
	}

	float MatrixATan2(RE::NiMatrix3& matrix, char option) {
		auto [lhs, rhs] = std::pair(0.0F, 0.0F);
		switch (option) {
			case 'H':
				lhs = matrix[1][0];
				rhs = matrix[1][1];
				break;
			case 'V':
				lhs = matrix[1][2];
				rhs = matrix[2][2];
				break;
			default:
				REX::FAIL("Unknown option = {:02X}", option);
				break;
		}
		return std::atan2(lhs, rhs);
	}

	float GetPitchDelta(RE::NiMatrix3& before, RE::NiMatrix3& after) {
		auto oldPitch = DEM_Utility::MatrixATan2(before, 'V');
		auto newPitch = DEM_Utility::MatrixATan2(after, 'V');
		return (oldPitch - newPitch) / 2.0F;
	}

	auto GetFiletime(std::filesystem::path filePath) {
		if (std::filesystem::exists(filePath) && std::filesystem::is_regular_file(filePath)) {
			auto fileTime = std::filesystem::last_write_time(filePath);
			return std::chrono::clock_cast<std::chrono::system_clock>(fileTime);
		}
		throw std::runtime_error("Invalid file on given path");
	}

}
