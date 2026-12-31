#include <vector>
#include <utility>
#include <string>
#include <cstring>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <type_traits>

#include "shared.hpp"

namespace {

	constexpr uint32_t k_profile_magic = 0x5052564E;
	constexpr uint32_t k_profile_version = 1;
	constexpr const char* k_profile_path = "C:\\Nerv-Fix\\players.bin";

	static_assert(std::is_trivially_copyable_v<player_profile_t>, "player profile must stay trivially copyable");

	player_profile_t capture_profile() {
		player_profile_t p{};
		p.knife = g_cfg->knife_changer;
		p.glove = g_cfg->glove_changer;
		p.agent = g_cfg->agent_changer;
		p.skin = g_cfg->skin_changer;
		return p;
	}

	void apply_profile(const player_profile_t& p) {
		g_cfg->knife_changer = p.knife;
		g_cfg->glove_changer = p.glove;
		g_cfg->agent_changer = p.agent;
		g_cfg->skin_changer = p.skin;
	}

	bool is_controller_entity(c_cs_player_controller* controller) {
		if (!valid_ptr(controller))
			return false;
		c_entity_identity* identity = controller->m_entity();
		if (valid_ptr(identity)) {
			const char* designer = identity->m_designer_name();
			if (valid_ptr(designer) && std::strcmp(designer, "cs_player_controller") == 0)
				return true;
		}
		const char* cls = controller->get_class_name();
		return valid_ptr(cls) && std::strcmp(cls, "CCSPlayerController") == 0;
	}

}

void c_changer::ensure_profiles_loaded() {
	if (m_profiles_loaded)
		return;
	m_profiles_loaded = true;

	std::ifstream file(k_profile_path, std::ios::binary);
	if (!file.is_open())
		return;

	uint32_t magic = 0, version = 0, count = 0, selected_len = 0;
	file.read(reinterpret_cast<char*>(&magic), sizeof(magic));
	file.read(reinterpret_cast<char*>(&version), sizeof(version));
	file.read(reinterpret_cast<char*>(&count), sizeof(count));
	file.read(reinterpret_cast<char*>(&selected_len), sizeof(selected_len));
	if (!file || magic != k_profile_magic || version != k_profile_version || selected_len > 128 || count > 128)
		return;

	if (selected_len > 0) {
		std::string selected(selected_len, '\0');
		file.read(selected.data(), selected_len);
		if (!file)
			return;
		m_file_selected_key = std::move(selected);
	}

	std::unordered_map<std::string, player_profile_t> loaded;
	loaded.reserve(count);
	for (uint32_t i = 0; i < count; ++i) {
		uint32_t key_len = 0;
		file.read(reinterpret_cast<char*>(&key_len), sizeof(key_len));
		if (!file || key_len == 0 || key_len > 128)
			return;
		std::string key(key_len, '\0');
		file.read(key.data(), key_len);
		player_profile_t profile{};
		file.read(reinterpret_cast<char*>(&profile), sizeof(profile));
		if (!file)
			return;
		loaded.emplace(std::move(key), profile);
	}
	m_profiles = std::move(loaded);
}

void c_changer::save_profiles() {
	ensure_profiles_loaded();
	if (!m_active_profile_key.empty())
		m_profiles[m_active_profile_key] = capture_profile();

	std::error_code ec;
	std::filesystem::create_directories("C:\\Nerv-Fix", ec);
	const std::string temp_path = std::string(k_profile_path) + ".tmp";
	std::ofstream file(temp_path, std::ios::binary | std::ios::trunc);
	if (!file.is_open())
		return;

	const uint32_t magic = k_profile_magic;
	const uint32_t version = k_profile_version;
	const uint32_t count = static_cast<uint32_t>(m_profiles.size());
	const uint32_t selected_len = static_cast<uint32_t>(m_active_profile_key.size());
	file.write(reinterpret_cast<const char*>(&magic), sizeof(magic));
	file.write(reinterpret_cast<const char*>(&version), sizeof(version));
	file.write(reinterpret_cast<const char*>(&count), sizeof(count));
	file.write(reinterpret_cast<const char*>(&selected_len), sizeof(selected_len));
	if (selected_len > 0)
		file.write(m_active_profile_key.data(), selected_len);
	for (const auto& entry : m_profiles) {
		const uint32_t key_len = static_cast<uint32_t>(entry.first.size());
		file.write(reinterpret_cast<const char*>(&key_len), sizeof(key_len));
		file.write(entry.first.data(), key_len);
		file.write(reinterpret_cast<const char*>(&entry.second), sizeof(entry.second));
	}
	file.close();
	if (!file)
		return;

	std::filesystem::remove(k_profile_path, ec);
	std::filesystem::rename(temp_path, k_profile_path, ec);
	m_last_profile_save_ms = GetTickCount64();
	m_profile_dirty = false;
}

void c_changer::ensure_initial_selection() {
	ensure_profiles_loaded();
	if (m_initial_selection_done)
		return;
	m_initial_selection_done = true;

	std::string selected = m_file_selected_key;
	if (selected.empty())
		selected = g_cfg->misc.m_selected_player;
	{
		std::lock_guard<std::mutex> lock(m_pending_mutex);
		m_display_selected_key = selected;
	}
	if (selected.empty())
		return;

	m_active_profile_key = selected;
	const auto it = m_profiles.find(selected);
	if (it != m_profiles.end())
		apply_profile(it->second);
	else
		m_profiles.emplace(selected, capture_profile());
}

void c_changer::sync_active_profile() {
	ensure_profiles_loaded();
	ensure_initial_selection();
	if (m_active_profile_key.empty())
		return;

	const player_profile_t current = capture_profile();
	auto it = m_profiles.find(m_active_profile_key);
	if (it == m_profiles.end()) {
		m_profiles.emplace(m_active_profile_key, current);
		m_profile_dirty = true;
	}
	else if (std::memcmp(&it->second, &current, sizeof(current)) != 0) {
		it->second = current;
		m_profile_dirty = true;
	}

	if (m_profile_dirty && GetTickCount64() - m_last_profile_save_ms >= 500)
		save_profiles();
}

void c_changer::refresh_players(bool force) {
	ensure_profiles_loaded();
	ensure_initial_selection();

	const uint64_t now = GetTickCount64();
	if (!force && now - m_last_refresh_ms < 500)
		return;
	m_last_refresh_ms = now;

	std::vector<player_entry_t> players;
	if (!g_interfaces || !g_interfaces->m_entity_system) {
		std::lock_guard<std::mutex> lock(m_players_mutex);
		m_players.clear();
		return;
	}

	int highest = -1;
	{
		const auto es_base = reinterpret_cast<std::uintptr_t>(g_interfaces->m_entity_system);
		for (int block = 63; block >= 0 && highest < 0; --block) {
			const auto chunk = *reinterpret_cast<const std::uintptr_t*>(es_base + 0x10 + static_cast<std::uintptr_t>(block) * 8);
			if (!chunk)
				continue;
			for (int slot = 511; slot >= 0; --slot) {
				if (*reinterpret_cast<const std::uintptr_t*>(chunk + 0x70ull * static_cast<std::uintptr_t>(slot))) {
					highest = block * 512 + slot;
					break;
				}
			}
		}
	}
	if (highest < 0 || highest > 32767) {
		const int fallback = g_interfaces->m_entity_system->get_highest_entity_index();
		highest = (fallback >= 0 && fallback <= 32767) ? fallback : 2047;
	}

	for (int i = 0; i <= highest; ++i) {
		auto* entity = g_interfaces->m_entity_system->get_base_entity(i);
		if (!valid_ptr(entity))
			continue;

		auto* controller = reinterpret_cast<c_cs_player_controller*>(entity);
		if (!is_controller_entity(controller))
			continue;

		const char* raw_name = controller->m_player_name();
		std::string name = "Player";
		if (valid_ptr(raw_name)) {
			const size_t len = strnlen(raw_name, 128);
			if (len > 0)
				name.assign(raw_name, len);
		}

		const uint64_t steam_id = controller->m_steam_id();
		std::string key = steam_id != 0 ? std::to_string(steam_id) : ("bot:" + std::to_string(i));

		bool duplicate = false;
		for (const auto& existing : players) {
			if (existing.m_key == key) {
				duplicate = true;
				break;
			}
		}
		if (duplicate)
			continue;

		player_entry_t entry;
		entry.m_key = std::move(key);
		entry.m_name = std::move(name);
		entry.m_steam_id = steam_id;
		entry.m_controller_index = i;

		const c_base_handle pawn_handle = controller->m_pawn();
		if (pawn_handle.is_valid()) {
			auto* pawn = g_interfaces->m_entity_system->Get<c_cs_player_pawn>(pawn_handle);
			if (valid_ptr(pawn)) {
				entry.m_team = pawn->m_team_num();
				entry.m_alive = pawn->is_alive();
			}
		}
		players.push_back(std::move(entry));
	}

	std::sort(players.begin(), players.end(), [](const player_entry_t& a, const player_entry_t& b) {
		return a.m_name < b.m_name;
	});

	if (static_cast<int>(players.size()) != m_last_logged_players) {
		m_last_logged_players = static_cast<int>(players.size());
		LOG_INFO("[players] found %d (highest=%d)", m_last_logged_players, highest);
	}

	std::lock_guard<std::mutex> lock(m_players_mutex);
	m_players = std::move(players);
}

void c_changer::request_player(const std::string& key) {
	std::lock_guard<std::mutex> lock(m_pending_mutex);
	m_pending_key = key;
	m_display_selected_key = key;
	m_has_pending_key = true;
}

std::vector<player_entry_t> c_changer::players_snapshot() {
	std::lock_guard<std::mutex> lock(m_players_mutex);
	return m_players;
}

std::string c_changer::selected_key_snapshot() {
	std::lock_guard<std::mutex> lock(m_pending_mutex);
	return m_display_selected_key;
}

void c_changer::select_player(const std::string& key) {
	ensure_profiles_loaded();
	ensure_initial_selection();
	refresh_players(true);

	{
		std::lock_guard<std::mutex> lock(m_pending_mutex);
		m_display_selected_key = key;
	}

	if (key == m_active_profile_key)
		return;

	if (!m_active_profile_key.empty())
		m_profiles[m_active_profile_key] = capture_profile();

	m_active_profile_key = key;
	m_active_target_key.clear();

	if (!key.empty()) {
		const auto it = m_profiles.find(key);
		if (it != m_profiles.end())
			apply_profile(it->second);
		else
			m_profiles.emplace(key, capture_profile());
	}

	save_profiles();
	g_skin_changer->should_update = true;
	g_glove_changer->should_update = true;
	g_agent_changer->should_update = true;
	LOG_INFO("[players] selected %s", key.c_str());
}

c_cs_player_pawn* c_changer::resolve_target(c_cs_player_controller** out_controller) {
	if (out_controller)
		*out_controller = nullptr;
	if (m_active_profile_key.empty() || !g_interfaces || !g_interfaces->m_entity_system)
		return nullptr;

	const player_entry_t* selected = nullptr;
	for (const auto& p : m_players) {
		if (p.m_key == m_active_profile_key) {
			selected = &p;
			break;
		}
	}
	if (!selected)
		return nullptr;

	auto* controller = reinterpret_cast<c_cs_player_controller*>(g_interfaces->m_entity_system->get_base_entity(selected->m_controller_index));
	if (!valid_ptr(controller) || !is_controller_entity(controller))
		return nullptr;
	if (selected->m_steam_id != 0 && controller->m_steam_id() != selected->m_steam_id)
		return nullptr;

	const c_base_handle pawn_handle = controller->m_pawn();
	if (!pawn_handle.is_valid())
		return nullptr;

	auto* pawn = g_interfaces->m_entity_system->Get<c_cs_player_pawn>(pawn_handle);
	if (!valid_ptr(pawn) || !pawn->m_entity())
		return nullptr;
	if (!pawn->is_player() || !pawn->m_entity()->is_safe_to_modify() || !pawn->is_alive())
		return nullptr;

	if (out_controller)
		*out_controller = controller;
	return pawn;
}

void c_changer::run() {
	if (!g_interfaces || !g_interfaces->m_network_client || !g_interfaces->m_entity_system || !g_item_schema->is_initialized())
		return;

	refresh_players();

	bool has_pending = false;
	std::string pending_key;
	{
		std::lock_guard<std::mutex> lock(m_pending_mutex);
		if (m_has_pending_key) {
			has_pending = true;
			pending_key = m_pending_key;
			m_pending_key.clear();
			m_has_pending_key = false;
		}
	}
	if (has_pending)
		select_player(pending_key);

	sync_active_profile();

	auto game_client = g_interfaces->m_network_client->GetNetworkGameClient();
	const bool in_game = g_interfaces->m_engine2_to_client && g_interfaces->m_engine2_to_client->IsConnected() && g_interfaces->m_engine2_to_client->IsInGame();
	if (!game_client || !in_game) {
		m_active_target_key.clear();
		return;
	}

	c_cs_player_controller* controller = nullptr;
	auto* target = resolve_target(&controller);
	if (!target) {
		m_active_target_key.clear();
		return;
	}

	if (m_active_target_key != m_active_profile_key) {
		m_active_target_key = m_active_profile_key;
		g_skin_changer->should_update = true;
		g_glove_changer->should_update = true;
		g_agent_changer->should_update = true;
	}

	g_ctx->m_observer_target = target;

	engine_data cur_engine_data;
	cur_engine_data.m_spawn_time = target->m_last_spawn_time_index();
	cur_engine_data.m_team = target->m_team_num();
	cur_engine_data.m_demo_tick = g_interfaces->m_engine2_to_client->GetCurrentDemoTick();

	if (!controller)
		controller = target->get_controller();
	if (!controller)
		return;

	cur_engine_data.m_steam_id = controller->m_steam_id();

	g_agent_changer->run(target, cur_engine_data);
	g_glove_changer->run(target, cur_engine_data);
	g_skin_changer->run(target, cur_engine_data);

	general_engine_backup = cur_engine_data;
}

static char* tier0_dup(const char* s)
{
	auto* p = (char*)g_interfaces->m_mem_alloc->alloc(strlen(s) + 1);
	memcpy(p, s, strlen(s) + 1);
	return p;
}

inline uint32_t to_hex(float Color[3])
{
	return 0xFF000000 + ((uint32_t)(Color[2] * 255) << 16) | ((uint32_t)(Color[1] * 255) << 8) | (uint32_t)(Color[0] * 255);
}

void process_weapon_color(const uint16_t& def_index, std::vector<uint32_t>& buffer) {

	int config_index = c_config::skin_changer_t::get_config_index(def_index);
	if (config_index == 0)
		return;

	auto& skin = g_cfg->skin_changer.weapon_skins[config_index];
	if (skin.paint_kit == 0 || !skin.m_custom_color)
		return;

	buffer = {
		to_hex(skin.m_color1),
		to_hex(skin.m_color2),
		to_hex(skin.m_color3),
		to_hex(skin.m_color4)
	};
}

void process_knife_color(const uint16_t& def_index, std::vector<uint32_t>& buffer) {

	const uint16_t selected_knife = g_item_schema->knives[g_cfg->knife_changer.m_knife].definition_index;
	if (selected_knife == 0)
		return;

	if (g_cfg->knife_changer.m_paint_kit == 0 || !g_cfg->knife_changer.m_custom_color)
		return;

	buffer = {
		to_hex(g_cfg->knife_changer.m_color1),
		to_hex(g_cfg->knife_changer.m_color2),
		to_hex(g_cfg->knife_changer.m_color3),
		to_hex(g_cfg->knife_changer.m_color4)
	};
}

void get_color(std::vector<uint32_t>& buffer) {
	// ...
}

void set_color(void* vector, const std::vector<uint32_t>& buffer) {

	for (int i = 0; i < 4; i++)
	{
		char name[16];
		snprintf(name, sizeof(name), "g_vColor%d", i);

		CompositeMaterialInputLooseVariable_t v{};
		v.m_strName = tier0_dup(name);
		v.m_nVariableType = LOOSE_VAR_COLOR4;
		v.m_cValueColor4 = buffer[i];

		//v125 = sub_180BF5380(v170, "g_nRandomSeed", v124);
		//g_append(&v136, v125);							<--
		static auto g_append = reinterpret_cast<void(__fastcall*)(void*, const CompositeMaterialInputLooseVariable_t*)>(g_opcodes->get_absolute_address(g_opcodes->scan(g_modules->m_modules.client_dll.get_name(), "E8 ? ? ? ? 48 8D 4D 20 E8 ? ? ? ? 48 8B 07 48 8B CF FF 50 20"), 0x1));
		g_append(vector, &v);
	}
}

void c_changer::on_build_material_hook(void* vector, c_econ_item_view* m_item)
{
	if (!m_item)
		return;

	const uint16_t def_index = m_item->m_definition_index();
	const bool is_knife = (def_index == WEAPON_KNIFE || def_index == WEAPON_KNIFE_T || (def_index >= WEAPON_BAYONET && def_index <= WEAPON_KNIFEKUKRI));

	std::vector<uint32_t> buffer;

	if (is_knife)
		process_knife_color(def_index, buffer);
	else
		process_weapon_color(def_index, buffer);

	if (buffer.empty())
		return;

	set_color(vector, buffer);
}
