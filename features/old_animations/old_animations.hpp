#pragma once
#include "../../main.hpp"

class c_old_animations {
public:
	void init();
	void tick();
	void on_level_shutdown();

private:
	enum state_t : int {
		state_off = 0,
		state_ready = 1,
		state_failed = 2
	};

	bool m_prepared = false;
	int m_state = state_off;
	bool m_need_scan = false;
	int m_scan_rounds = 0;
	bool m_prev_want = false;
	bool m_fail_logged = false;
	int m_logged_applied = -1;

	bool prepare();
	void scan();
	int apply(bool want);
};

inline const auto g_old_animations = std::make_unique<c_old_animations>();
