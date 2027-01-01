#include "hpp/utility.hpp"

namespace DEM_Values {

	#define AtomicFloat std::atomic<float>

	namespace Config {

		AtomicFloat fEdgePixelsLeft{ 0.0F };
		AtomicFloat fEdgePixelsRight{ 0.0F };
		AtomicFloat fEdgePixelsTop{ 0.0F };
		AtomicFloat fEdgePixelsBottom{ 0.0F };

		AtomicFloat fSpeedX{ 75.0F };
		AtomicFloat fSpeedY{ 50.0F };

		bool bLeftEdgePercent{ true };
		float fLeftEdgeValue{ 10.0F };

		bool bRightEdgePercent{ true };
		float fRightEdgeValue{ 10.0F };

		bool bTopEdgePercent{ false };
		float fTopEdgeValue{ 100.0F };

		bool bBottomEdgePercent{ false };
		float fBottomEdgeValue{ 50.0F };

	}

	namespace Shared {

		// screen
		AtomicFloat fScreenWidth{ 0.0F };
		AtomicFloat fScreenHeight{ 0.0F };

		// cursor
		AtomicFloat fCursorPosX{ 0.0F };
		AtomicFloat fCursorPosY{ 0.0F };

		// timer
		AtomicFloat fFrameDelta{ 0.0F };

	}

	void LoadConfig(std::string reason) {
		REX::INFO("Update config on {}", reason);
		
		CSimpleIniA ini;
		ini.SetUnicode();
		static auto filePath = ConfigPath;
		auto error = ini.LoadFile(filePath.data());
		if (error < SI_OK) REX::FAIL("Config file error");

		#define ReadBool(S,K) Config::K = ini.GetBoolValue(S,#K,Config::K)
		#define ReadFloat(S,K) Config::K = ini.GetDoubleValue(S,#K,Config::K)

		ReadFloat("Speed", fSpeedX);
		ReadFloat("Speed", fSpeedY);
		ReadBool("LeftEdge", bLeftEdgePercent);
		ReadFloat("LeftEdge", fLeftEdgeValue);
		ReadBool("RightEdge", bRightEdgePercent);
		ReadFloat("RightEdge", fRightEdgeValue);
		ReadBool("TopEdge", bTopEdgePercent);
		ReadFloat("TopEdge", fTopEdgeValue);
		ReadBool("BottomEdge", bBottomEdgePercent);
		ReadFloat("BottomEdge", fBottomEdgeValue);

		#undef ReadBool
		#undef ReadFloat

		// helpers
		#define EdgePixels(S) Config::fEdgePixels##S
		#define EdgePercent(S) Config::b##S##EdgePercent
		#define EdgeValue(S) Config::f##S##EdgeValue
		#define SideType(T) Shared::fScreen##T
		// functors
		#define ResolvePercent(S,T) EdgePixels(S) = EdgePercent(S) ? SideType(T) * EdgeValue(S) / 100.0F : EdgeValue(S)
		#define LogEdge(S) REX::INFO("fEdgePixels{} = {}", #S, EdgePixels(S).load())
		// execution
		ResolvePercent(Left, Width);
		ResolvePercent(Right, Width);
		ResolvePercent(Top, Height);
		ResolvePercent(Bottom, Height);
		LogEdge(Left);
		LogEdge(Right);
		LogEdge(Top);
		LogEdge(Bottom);
		// done
		#undef EdgePixels
		#undef EdgePercent
		#undef EdgeValue
		#undef ResolvePercent
		#undef LogEdge
	}

	#undef AtomicFloat

}
