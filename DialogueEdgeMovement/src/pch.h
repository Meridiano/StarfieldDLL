#pragma once

#define NOMINMAX
#include "RE/Starfield.h"
#include "SFSE/SFSE.h"

// dx12
#include <d3d12.h>
#pragma comment(lib, "d3d12.lib")
#include <dxgi1_4.h>
#pragma comment(lib, "dxgi.lib")

// microslop
#include <xinput.h>
#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

// custom
#include <numbers>
#include "SimpleIni.h"
#define SleepFor(N,T) std::this_thread::sleep_for(std::chrono::T(N))
#define ConfigPath std::format("Data/SFSE/Plugins/{}.ini", SFSE::GetPluginName())
#define ScopedEnum(N,T,...) struct N##Scope { enum N##Enum : T { __VA_ARGS__ }; }; using N = N##Scope::N##Enum
#define SteadyTimePoint(N,L,D) auto N=std::chrono::steady_clock::now();static auto L=N;auto D=std::chrono::duration<float>(N-L).count()
