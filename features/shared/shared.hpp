#pragma once

#include "../../main.hpp"
#include "item_schema.hpp"
#include "data.hpp"

#include "../skin_changer/skin_changer.hpp"
#include "../glove_changer/glove_changer.hpp"
#include "../agent_changer/agent_changer.hpp"

#include <string>
#include <unordered_map>
#include <vector>
#include <mutex>

struct player_entry_t {
	std::string m_key;
	std::string m_name;
	uint64_t m_steam_id = 0;
	int m_controller_index = -1;
	int m_team = 0;
	bool m_alive = false;
};

struct player_profile_t {
	c_config::knife_changer_t knife;
	c_config::glove_changer_t glove;
	c_config::agent_changer_t agent;
	c_config::skin_changer_t skin;
};

class c_changer {
public:
	void run();
	void on_build_material_hook(void* vector, c_econ_item_view* m_item);

	void refresh_players(bool force = false);
	void select_player(const std::string& key);
	void request_player(const std::string& key);
	std::vector<player_entry_t> players_snapshot();
	std::string selected_key_snapshot();

private:
	mutable std::mutex m_players_mutex;
	mutable std::mutex m_pending_mutex;
	std::string m_pending_key;
	std::string m_display_selected_key;
	bool m_has_pending_key = false;
	std::vector<player_entry_t> m_players;
	std::unordered_map<std::string, player_profile_t> m_profiles;
	std::string m_active_profile_key;
	std::string m_file_selected_key;
	std::string m_active_target_key;
	uint64_t m_last_refresh_ms = 0;
	uint64_t m_last_profile_save_ms = 0;
	bool m_profiles_loaded = false;
	bool m_initial_selection_done = false;
	bool m_profile_dirty = false;
	int m_last_logged_players = -1;

	void ensure_profiles_loaded();
	void save_profiles();
	void ensure_initial_selection();
	void sync_active_profile();
	c_cs_player_pawn* resolve_target(c_cs_player_controller** out_controller);
};

inline const auto g_changer = std::make_unique<c_changer>();