#pragma once

class CLightBinnerGpu;
class CAggregateSceneObject;
class CSceneObjectInfo;
class i_network_string_table;

class c_hook {
	void* m_function = nullptr;
	void* m_detour = nullptr;
	void* m_trampoline = nullptr;
	void** m_slot = nullptr;
	void* m_slot_original = nullptr;
	bool m_enabled = false;

	static bool is_executable(const void* address) {
		if (!address)
			return false;

		MEMORY_BASIC_INFORMATION mbi{};
		if (!VirtualQuery(address, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT)
			return false;

		const DWORD protect = mbi.Protect & 0xFF;
		return protect == PAGE_EXECUTE || protect == PAGE_EXECUTE_READ || protect == PAGE_EXECUTE_READWRITE || protect == PAGE_EXECUTE_WRITECOPY;
	}

public:
	bool hook(void* target, void* dtr) {
		if (m_enabled) {
			LOG_ERROR(xorstr_("[c_hook] already enabled %p"), m_function);
			return false;
		}
		if (!target || !dtr) {
			LOG_ERROR(xorstr_("[c_hook] invalid target %p detour %p"), target, dtr);
			return false;
		}
		if (!is_executable(target)) {
			LOG_ERROR(xorstr_("[c_hook] target not executable %p"), target);
			return false;
		}

		m_function = target;
		m_detour = dtr;

		MH_STATUS create_status = MH_CreateHook(m_function, m_detour, &m_trampoline);
		if (create_status != MH_OK) {
			LOG_ERROR(xorstr_("[c_hook] MH_CreateHook failed: %d target %p"), create_status, target);
			m_function = nullptr;
			m_detour = nullptr;
			m_trampoline = nullptr;
			return false;
		}

		MH_STATUS enable_status = MH_EnableHook(m_function);
		if (enable_status != MH_OK) {
			LOG_ERROR(xorstr_("[c_hook] MH_EnableHook failed: %d target %p"), enable_status, target);
			MH_RemoveHook(m_function);
			m_function = nullptr;
			m_detour = nullptr;
			m_trampoline = nullptr;
			return false;
		}

		m_enabled = true;
		return true;
	}

	bool hook(uintptr_t target, void* dtr) {
		return hook(reinterpret_cast<void*>(target), dtr);
	}

	// Replaces a single pointer slot (e.g. vtable entry). Chains cleanly with other
	// tools that already patched the slot (HLAE) or detoured the pointed function.
	bool hook_slot(void** slot, void* dtr) {
		if (m_enabled) {
			LOG_ERROR(xorstr_("[c_hook] already enabled %p"), m_function);
			return false;
		}
		if (!slot || !*slot || !dtr || !is_executable(*slot)) {
			LOG_ERROR(xorstr_("[c_hook] invalid slot %p original %p detour %p"), slot, slot ? *slot : nullptr, dtr);
			return false;
		}

		DWORD old_protect = 0;
		if (!VirtualProtect(slot, sizeof(void*), PAGE_READWRITE, &old_protect)) {
			LOG_ERROR(xorstr_("[c_hook] VirtualProtect failed slot %p"), slot);
			return false;
		}

		m_slot = slot;
		m_slot_original = *slot;
		m_detour = dtr;
		m_trampoline = m_slot_original;
		*slot = dtr;

		DWORD restore_protect = 0;
		VirtualProtect(slot, sizeof(void*), old_protect, &restore_protect);
		FlushInstructionCache(GetCurrentProcess(), slot, sizeof(void*));

		m_enabled = true;
		return true;
	}

	template <typename tOriginal>
	tOriginal get_original() {
		return reinterpret_cast<tOriginal>(m_trampoline);
	}

	bool is_enabled() const {
		return m_enabled;
	}

	void unhook() {
		if (!m_enabled)
			return;

		if (m_slot) {
			DWORD old_protect = 0;
			if (VirtualProtect(m_slot, sizeof(void*), PAGE_READWRITE, &old_protect)) {
				if (*m_slot == m_detour)
					*m_slot = m_slot_original;
				DWORD restore_protect = 0;
				VirtualProtect(m_slot, sizeof(void*), old_protect, &restore_protect);
				FlushInstructionCache(GetCurrentProcess(), m_slot, sizeof(void*));
			}
		}
		else if (m_function) {
			MH_DisableHook(m_function);
			MH_RemoveHook(m_function);
		}

		m_enabled = false;
		m_function = nullptr;
		m_detour = nullptr;
		m_trampoline = nullptr;
		m_slot = nullptr;
		m_slot_original = nullptr;
	}
};

enum e_frame_stage {
	FRAME_UNDEFINED = -1,
	FRAME_START,
	FRAME_NET_UPDATE_START,
	FRAME_NET_UPDATE_POSTDATAUPDATE_START,
	FRAME_NET_UPDATE_POSTDATAUPDATE_END,
	FRAME_NET_UPDATE_END,
	FRAME_RENDER_START,
	FRAME_RENDER_END
};

class i_csgo_input;

namespace hooks {

	namespace mouse_input_enabled {
		inline c_hook m_mouse_input_enabled;
		bool __fastcall hk_mouse_input_enabled(void* rcx);
	}

	namespace enable_cursor {
		inline c_hook m_enable_cursor;
		inline bool m_enable_cursor_input = true;
		void* __fastcall hk_enable_cursor(void* rcx, bool active);
	}

	namespace frame_stage_notify {
		inline c_hook m_frame_stage_notify;
		void hk_frame_stage_notify(void* source_to_client, int stage);
	}

	namespace fire_event_client_side {
		inline c_hook m_fire_event_client_side;
		bool __fastcall hk_fire_event_client_side(void* p_game_event_manager, void* p_game_event);
	}

	namespace level_init {
		inline c_hook m_level_init;
		__int64 __fastcall hk_level_init(void* rcx, void* rdx);
	}

	namespace level_shutdown {
		inline c_hook m_level_shutdown;
		__int64 __fastcall hk_level_shutdown(void* rcx);
	}

	namespace smoke_voxel_draw {
		inline c_hook m_smoke_voxel_draw;
		void* __fastcall hk_smoke_voxel_draw(void* a1, void* a2, int a3, int a4, void* a5, void* a6);
	}

	namespace draw_flashbang_overlay {
		inline c_hook m_draw_flashbang_overlay;
		void __fastcall hk_draw_flashbang_overlay(void* a1, int a2, __int64* a3, __int64 a4, __m128* a5);
	}

	namespace firstperson_legs_prepass {
		inline c_hook m_firstperson_legs_prepass;
		void __fastcall hk_firstperson_legs_prepass(void* a1, void* a2, void* a3, void* a4, void* a5);
	}

	namespace present {
		inline c_hook m_present;
		HRESULT hk_present(IDXGISwapChain* swap_chain, unsigned int sync_interval, unsigned int flags);
	}

	namespace resize_buffers {
		inline c_hook m_resize_buffers;
		HRESULT hk_resize_buffers(IDXGISwapChain* swap_chain, UINT buffer_count, UINT width, UINT height, DXGI_FORMAT new_format, UINT swap_chain_flags);
	}

	namespace create_swap_chain {
		inline c_hook m_create_swap_chain;
		HRESULT __stdcall hk_create_swap_chain(IDXGIFactory* factory, IUnknown* device, DXGI_SWAP_CHAIN_DESC* desc, IDXGISwapChain** swap_chain);
	}

	namespace build_material
	{
		inline c_hook m_build_material;
		void* __fastcall hk_build_material(void* rcx, const char* string, void* vector);
	}

	namespace draw_array_light
	{
		inline c_hook m_draw_array_light;
		void __fastcall hk_draw_array_light(CLightBinnerGpu* pLightBinnerGPU, CAggregateSceneObject* pAggregateSceneObject, CSceneObjectInfo* a3);
	}

	namespace check_table
	{
		inline c_hook m_check_table;
		int64_t __fastcall hk_check_table(i_network_string_table* pNetworkStringTable, const char* pPathVnmskel);
	}

	namespace skybox_draw_array
	{
		inline c_hook m_skybox_draw_array;
		void __fastcall hk_skybox_draw_array(void* rcx, void* rdx, void* pSceneData, int iDataCount, int a5, void* a6, void* a7);
	}

}

class c_hooks {
public:
	bool initialize();
	void destroy();
};

inline const auto g_hooks = std::make_unique<c_hooks>();
