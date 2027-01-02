namespace DEM_Data {

	ScopedEnum(SwapChainMethods, std::uint32_t,
		QueryInterface = 0,
		AddRef,
		Release,
		SetPrivateData,
		SetPrivateDataInterface,
		GetPrivateData,
		GetParent,
		GetDevice,
		Present,
		GetBuffer,
		SetFullscreenState,
		GetFullscreenState,
		GetDesc,
		ResizeBuffers,
		ResizeTarget,
		GetContainingOutput,
		GetFrameStatistics,
		GetLastPresentCount,
		// end of table
		kTotal
	);
	static_assert(SwapChainMethods::kTotal == 18);

	ScopedEnum(SwapChain1Methods, std::uint32_t,
		GetDesc1 = SwapChainMethods::kTotal,
		GetFullscreenDesc,
		GetIntPtr,
		GetCoreWindow,
		Present1,
		IsTemporaryMonoSupported,
		GetRestrictToOutput,
		SetBackgroundColor,
		GetBackgroundColor,
		SetRotation,
		GetRotation,
		// end of table
		kTotal
	);
	static_assert(SwapChain1Methods::kTotal == 29);

	class CursorMoveEvent : public RE::IDEvent {
	public:
		virtual ~CursorMoveEvent();
		// members
		std::int32_t posX;
		std::int32_t posY;
	};
	static_assert(sizeof(CursorMoveEvent) == 0x40);

	class MouseMoveEvent : public RE::IDEvent {
	public:
		virtual ~MouseMoveEvent();
		// members
		std::int32_t deltaX;
		std::int32_t deltaY;
	};
	static_assert(sizeof(MouseMoveEvent) == 0x40);

}
