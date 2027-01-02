#include "hpp/process.hpp"

namespace DEM_Hooks {

	#define MouseActive DEM_Utility::CanBeUpdated() && DEM_Values::Config::bUseMouse

	struct MainFrameHook {
		static std::uintptr_t NEW(std::uintptr_t a1, std::uintptr_t a2, std::int32_t a3, std::int32_t a4) {
			DEM_Process::EveryFrame::Config("MainFrameHook");
			DEM_Process::EveryFrame::Mouse(MouseActive);
			return OLD(a1, a2, a3, a4);
		}
		static inline REL::THook OLD{ REL::ID(140241), 0xC0, NEW };
	};

	struct PlayerUpdateHook {
		static void NEW(RE::PlayerCharacter* player, float delta) {
			OLD(player, delta);
			static DEM_Process::NodeModifier puh("PlayerUpdateHook");
			puh.MakeAttempt(DEM_Values::Config::bUseMouse ? 0 : 1);
		}
		static inline REL::THook OLD{ REL::ID(99411), 0xE2, NEW };
	};

	struct InputEventHook {
		static void NEW(RE::BSInputEventSingleUser* singleUser, RE::InputEvent* queueHead) {
			for (auto event = queueHead; event; event = event->next) {
				switch (event->eventType) {
					case RE::InputEvent::EventType::kCursorMove: {
						auto cursorEvent = static_cast<DEM_Data::CursorMoveEvent*>(event);
						if (MouseActive) {
							// move cursor
							cursorEvent->posX = std::int32_t(DEM_Values::Shared::fScreenWidth / 2.0F);
							cursorEvent->posY = std::int32_t(DEM_Values::Shared::fScreenHeight / 2.0F);
						} else {
							// save cursor
							DEM_Values::Shared::fCursorPosX = (float)cursorEvent->posX;
							DEM_Values::Shared::fCursorPosY = (float)cursorEvent->posY;
						}
					}   break;
					case RE::InputEvent::EventType::kMouseMove: {
						auto mouseEvent = static_cast<DEM_Data::MouseMoveEvent*>(event);
						DEM_Values::Shared::fMouseDeltaX = (float)mouseEvent->deltaX;
						DEM_Values::Shared::fMouseDeltaY = (float)mouseEvent->deltaY;
						static DEM_Process::NodeModifier ieh("InputEventHook");
						ieh.MakeAttempt(DEM_Values::Config::bUseMouse ? 2 : 0);
					}   break;
				}
			}
			OLD(singleUser, queueHead);
		}
		static inline REL::THookVFT OLD{ REL::ID(469743), 0x1, NEW };
	};

	#undef MouseActive

	struct PresentHook {
		static HRESULT NEW(IDXGISwapChain* swapChain, std::uint32_t syncInterval, std::uint32_t flags) {
			if (swapChain) {
				static thread_local std::pair sizes{ 0.0F, 0.0F };
				if (DXGI_SWAP_CHAIN_DESC desc{ 0 }; swapChain->GetDesc(&desc) == S_OK) sizes = {
					static_cast<float>(desc.BufferDesc.Width),
					static_cast<float>(desc.BufferDesc.Height)
				};
				DEM_Process::EveryFrame::Screen(sizes.first, sizes.second);
				DEM_Process::EveryFrame::Delta();
			}
			return OLD(swapChain, syncInterval, flags);
		}
		static inline REL::Relocation<decltype(NEW)> OLD;
	};

	struct Present1Hook {
		static HRESULT NEW(IDXGISwapChain1* swapChain, std::uint32_t syncInterval, std::uint32_t flags, const DXGI_PRESENT_PARAMETERS* params) {
			if (swapChain) {
				static thread_local std::pair sizes{ 0.0F, 0.0F };
				if (DXGI_SWAP_CHAIN_DESC1 desc{ 0 }; swapChain->GetDesc1(&desc) == S_OK) sizes = {
					static_cast<float>(desc.Width),
					static_cast<float>(desc.Height)
				};
				DEM_Process::EveryFrame::Screen(sizes.first, sizes.second);
				DEM_Process::EveryFrame::Delta();
			}
			return OLD(swapChain, syncInterval, flags, params);
		}
		static inline REL::Relocation<decltype(NEW)> OLD;
	};

	void InstallPresentHooks() {
		auto address = DEM_Utility::GetSwapChainVTable();
		if (!address) REX::FAIL("SwapChain virtual table not found");
		else {
			static REL::Relocation target{ address };
			PresentHook::OLD = target.write_vfunc(DEM_Data::SwapChainMethods::Present, PresentHook::NEW);
			Present1Hook::OLD = target.write_vfunc(DEM_Data::SwapChain1Methods::Present1, Present1Hook::NEW);
			REX::INFO("Present hooks installed at {:X}", address);
		}
	}

}
