#include "hpp/values.hpp"

namespace DEM_Process {
	
	namespace EveryFrame {

		void Screen(float newWidth, float newHeight) {
			float oldWidth = DEM_Values::Shared::fScreenWidth.load();
			float oldHeight = DEM_Values::Shared::fScreenHeight.load();
			bool width = (newWidth != 0.0F) && (newWidth != oldWidth);
			bool height = (newHeight != 0.0F) && (newHeight != oldHeight);
			if (width || height) {
				REX::INFO("Screen size change from {}:{} to {}:{}", oldWidth, oldHeight, newWidth, newHeight);
				DEM_Values::Shared::fScreenWidth.store(newWidth);
				DEM_Values::Shared::fScreenHeight.store(newHeight);
				DEM_Values::LoadConfig("ModifyScreenSize");
			}
		}

		void Delta() {
			SteadyTimePoint(newPoint, lastPoint, newDelta);
			DEM_Values::Shared::fFrameDelta = newDelta;
			lastPoint = newPoint;
		}

		void Config(std::string source) {
			SteadyTimePoint(newPoint, lastPoint, newDelta);
			static auto lastDelta = newDelta;
			constexpr float one = 1.0F;
			if (lastDelta += newDelta; lastDelta >= one) {
				static auto filePath = ConfigPath;
				auto newTime = DEM_Utility::GetFiletime(filePath);
				if (static auto lastTime = newTime; lastTime != newTime) {
					DEM_Values::LoadConfig(source);
					lastTime = newTime;
				}
				lastDelta -= one;
			}
			lastPoint = newPoint;
		}

		void Mouse(bool newMouse) {
			static bool lastMouse = newMouse;
			if (newMouse) DEM_Utility::CursorMenu::SET(false);
			else {
				bool newVisible = DEM_Utility::CursorMenu::GET();
				static bool lastVisible = newVisible;
				if (lastMouse) {
					// restore cursor
					DEM_Utility::CursorMenu::SET(lastVisible);
				}
				lastVisible = newVisible;
			}
			lastMouse = newMouse;
		}

	}

	namespace Rotation {

		RE::NiMatrix3 GET(RE::NiNode* node) {
			return node->local.rotate;
		}

		RE::NiMatrix3 SET(RE::NiNode* node, RE::NiMatrix3& matrix, float deltaX) {
			node->local.rotate = matrix;
			auto parentNode = node->parent;
			node->world.rotate = parentNode ? matrix * parentNode->world.rotate : matrix;
			static RE::NiUpdateData updateData = {};
			node->Update(&updateData);
			// push to player
			if (auto player = RE::PlayerCharacter::GetSingleton(); player) {
				auto z = DEM_Utility::MatrixATan2(node->world.rotate, 'H');
				player->data.angle.x = deltaX;
				player->data.angle.z = z;
			}
			return matrix;
		}

	}

	void ModifyFromCursor(RE::NiNode* cameraNode, bool previous, bool current) {
		// const
		constexpr float fDegToRad = std::numbers::pi / 180.0F;
		constexpr float fMaxPitch = 80.0F * fDegToRad;
		// statics
		static float yawOffset = 0.0F;
		static float pitchOffset = 0.0F;
		static RE::NiMatrix3 gameRotation;
		static RE::NiMatrix3 savedRotation;
		// checks
		std::uint8_t mask = (previous ? 1 : 0) + (current ? 2 : 0);
		switch (mask) {
			case 0:
				savedRotation = Rotation::GET(cameraNode);
				break;
			case 1:
				// on exit valid state
				break;
			case 2:
				// on enter valid state
				gameRotation = Rotation::GET(cameraNode);
				yawOffset = pitchOffset = 0.0F;
				break;
			case 3: {
				// closer to edge = move faster
				auto EdgeDepth = [](float distance, float zone) {
					return (zone > 0.0F) ? std::clamp(1.0F - distance / zone, 0.0F, 1.0F) : 0.0F;
				};
				std::initializer_list<float> maxList = {
					EdgeDepth(DEM_Values::Shared::fCursorPosX, DEM_Values::Config::fEdgePixelsLeft),
					EdgeDepth(DEM_Values::Shared::fScreenWidth - DEM_Values::Shared::fCursorPosX, DEM_Values::Config::fEdgePixelsRight),
					EdgeDepth(DEM_Values::Shared::fCursorPosY, DEM_Values::Config::fEdgePixelsTop),
					EdgeDepth(DEM_Values::Shared::fScreenHeight - DEM_Values::Shared::fCursorPosY, DEM_Values::Config::fEdgePixelsBottom)
				};
				float strength = std::max(maxList);
				float fromCenterX = 2.0F * DEM_Values::Shared::fCursorPosX / DEM_Values::Shared::fScreenWidth - 1.0F;
				float fromCenterY = 1.0F - 2.0F * DEM_Values::Shared::fCursorPosY / DEM_Values::Shared::fScreenHeight;
				float fromCenterLength = std::hypot(fromCenterX, fromCenterY);
				if (strength > 0.0F && fromCenterLength > 0.0F) {
					float delta = DEM_Values::Shared::fFrameDelta.load();
					float step = strength / fromCenterLength * delta * fDegToRad;
					yawOffset += fromCenterX * DEM_Values::Config::fSpeedX * step;
					pitchOffset += fromCenterY * DEM_Values::Config::fSpeedY * step;
				}
				float gamePitch = DEM_Utility::MatrixATan2(gameRotation, 'V');
				pitchOffset = std::clamp(pitchOffset, -fMaxPitch - gamePitch, fMaxPitch - gamePitch);
				// make yaw
				float cosYaw = std::cos(yawOffset), sinYaw = std::sin(yawOffset);
				RE::NiMatrix3 yaw = {
					cosYaw, -sinYaw, 0.0F, 0.0F,
					sinYaw,  cosYaw, 0.0F, 0.0F,
					  0.0F,    0.0F, 1.0F, 0.0F
				};
				// make pitch
				float cosPitch = std::cos(pitchOffset), sinPitch = std::sin(pitchOffset);
				RE::NiMatrix3 pitch = {
					1.0F,      0.0F,     0.0F, 0.0F,
					0.0F,  cosPitch, sinPitch, 0.0F,
					0.0F, -sinPitch, cosPitch, 0.0F
				};
				// push
				auto newRotation = pitch * gameRotation * yaw;
				auto pitchDelta = DEM_Utility::GetPitchDelta(savedRotation, newRotation);
				savedRotation = Rotation::SET(cameraNode, newRotation, pitchDelta);
			}   break;
		}
	}

	void ModifyFromMouse(RE::NiNode* cameraNode, bool previous, bool current) {
		// const
		constexpr float fDegToRad = std::numbers::pi / 180.0F;
		constexpr float fMaxPitch = 80.0F * fDegToRad;
		constexpr float fMouseMult = 0.05F;
		#define fMouseScale DEM_Utility::MouseSensitivity() * fDegToRad * fMouseMult
		// statics
		static float yawOffset = 0.0F;
		static float pitchOffset = 0.0F;
		static RE::NiMatrix3 gameRotation;
		static RE::NiMatrix3 savedRotation;
		// checks
		std::uint8_t mask = (previous ? 1 : 0) + (current ? 2 : 0);
		switch (mask) {
			case 0:
				savedRotation = Rotation::GET(cameraNode);
				break;
			case 1:
				// on exit valid state
				break;
			case 2:
				// on enter valid state
				gameRotation = Rotation::GET(cameraNode);
				yawOffset = pitchOffset = 0.0F;
				break;
			case 3: {
				yawOffset += DEM_Values::Shared::fMouseDeltaX * DEM_Values::Config::fSpeedX * fMouseScale;
				pitchOffset -= DEM_Values::Shared::fMouseDeltaY * DEM_Values::Config::fSpeedY * fMouseScale;
				float gamePitch = DEM_Utility::MatrixATan2(gameRotation, 'V');
				pitchOffset = std::clamp(pitchOffset, -fMaxPitch - gamePitch, fMaxPitch - gamePitch);
				// make yaw
				float cosYaw = std::cos(yawOffset), sinYaw = std::sin(yawOffset);
				RE::NiMatrix3 yaw = {
					cosYaw, -sinYaw, 0.0F, 0.0F,
					sinYaw,  cosYaw, 0.0F, 0.0F,
					0.0F,      0.0F, 1.0F, 0.0F
				};
				// make pitch
				float cosPitch = std::cos(pitchOffset), sinPitch = std::sin(pitchOffset);
				RE::NiMatrix3 pitch = {
					1.0F,      0.0F,     0.0F, 0.0F,
					0.0F,  cosPitch, sinPitch, 0.0F,
					0.0F, -sinPitch, cosPitch, 0.0F
				};
				// push
				auto newRotation = pitch * gameRotation * yaw;
				auto pitchDelta = DEM_Utility::GetPitchDelta(savedRotation, newRotation);
				savedRotation = Rotation::SET(cameraNode, newRotation, pitchDelta);
			}   break;
		}
		#undef fMouseScale
	}

	class NodeModifier {
	private:
		std::string name{ "" };
		bool previous{ false };
	public:
		NodeModifier(std::string arg) {
			name = arg;
			previous = false;
		}
		void MakeAttempt(std::uint8_t mode) {
			if (!mode) return;
			if (auto camera = RE::PlayerCamera::GetSingleton(); camera) {
				if (auto cameraNode = camera->cameraRoot.get(); cameraNode) {
					bool current = DEM_Utility::CanBeUpdated();
					switch (mode) {
						case 1:
							DEM_Process::ModifyFromCursor(cameraNode, previous, current);
							break;
						case 2:
							DEM_Process::ModifyFromMouse(cameraNode, previous, current);
							break;
						default:
							REX::FAIL("Unknown attempt mode");
							break;
					}
					previous = current;
				}
			}
		}
	};

}
