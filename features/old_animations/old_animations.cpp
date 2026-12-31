#include "old_animations.hpp"
#include "../../valve/interfaces/interfaces.hpp"

#include <chrono>
#include <cstring>
#include <iterator>

namespace {

	struct anim_pair_t {
		const char* m_stock;
		const char* m_legacy;
		const char* m_alt;
	};

	constexpr anim_pair_t k_anim_pairs[] = {
		{ "animation/anims/viewmodel/pistol/pistol_glock18/idle_glock.vnmclip", "animation/legacy/g18idle.vnmclip",
		  "animation/anims/legacymdl/pistol/pistol_glock18/idle_glock.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_glock18/draw_glock.vnmclip", "animation/legacy/g18draw.vnmclip",
		  "animation/anims/legacymdl/pistol/pistol_glock18/draw_glock.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_glock18/shoot1_glock.vnmclip", "animation/legacy/g18shoot.vnmclip",
		  "animation/anims/legacymdl/pistol/pistol_glock18/shoot1_glock.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_glock18/shoot_empty_glock.vnmclip", "animation/legacy/g18shoote.vnmclip",
		  "animation/anims/legacymdl/pistol/pistol_glock18/shoot_empty_glock.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_glock18/reload_glock.vnmclip", "animation/legacy/g18reload.vnmclip",
		  "animation/anims/legacymdl/pistol/pistol_glock18/reload_glock.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_glock18/reload_empty_glock.vnmclip", "animation/legacy/g18reloade.vnmclip",
		  "animation/anims/legacymdl/pistol/pistol_glock18/reload_empty_glock.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_glock18/lookat01_glock.vnmclip", "animation/legacy/g18look.vnmclip",
		  "animation/anims/legacymdl/pistol/pistol_glock18/lookat01_glock.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/draw_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/draw_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/draw_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/heavy_backstab_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/heavy_backstab_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/heavy_backstab_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/heavy_hit1_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/heavy_hit1_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/heavy_hit1_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/heavy_miss1_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/heavy_miss1_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/heavy_miss1_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/idle2_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/idle2_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/idle2_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/idle_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/idle_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/idle_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/light_backstab2_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_backstab2_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_backstab2_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/light_backstab_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_backstab_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_backstab_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/light_hit1_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_hit1_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_hit1_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/light_hit2_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_hit2_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_hit2_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/light_miss1_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_miss1_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_miss1_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/_default_knife/light_miss2_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_miss2_knife.vnmclip", "animation/anims/legacymdl/knife/_default_knife/light_miss2_knife.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/draw_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/draw_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/draw_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/heavy_backstab_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/heavy_backstab_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/heavy_backstab_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/heavy_hit1_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/heavy_hit1_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/heavy_hit1_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/heavy_miss1_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/heavy_miss1_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/heavy_miss1_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/idle1_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/idle1_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/idle1_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/idle2_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/idle2_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/idle2_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/light_backstab2_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_backstab2_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_backstab2_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/light_backstab_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_backstab_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_backstab_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/light_hit1_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_hit1_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_hit1_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/light_hit2_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_hit2_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_hit2_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/light_miss1_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_miss1_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_miss1_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/light_miss2_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_miss2_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/light_miss2_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/lookat01_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/lookat01_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/lookat01_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bayonet/lookat01_draw_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/lookat01_draw_bayonet.vnmclip", "animation/anims/legacymdl/knife/knife_bayonet/lookat01_draw_bayonet.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/draw_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/draw_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/draw_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/heavy_backstab_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/heavy_backstab_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/heavy_backstab_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/heavy_hit1_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/heavy_hit1_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/heavy_hit1_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/heavy_miss1_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/heavy_miss1_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/heavy_miss1_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/idle1_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/idle1_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/idle1_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/light_backstab2_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_backstab2_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_backstab2_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/light_backstab_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_backstab_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_backstab_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/light_hit1_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_hit1_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_hit1_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/light_hit2_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_hit2_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_hit2_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/light_miss1_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_miss1_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_miss1_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/light_miss2_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_miss2_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/light_miss2_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_bowie/lookat01_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/lookat01_bowie.vnmclip", "animation/anims/legacymdl/knife/knife_bowie/lookat01_bowie.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/draw2_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/draw2_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/draw2_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/draw_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/draw_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/draw_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/heavy_backstab_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/heavy_backstab_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/heavy_backstab_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/heavy_hit1_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/heavy_hit1_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/heavy_hit1_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/heavy_miss1_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/heavy_miss1_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/heavy_miss1_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/idle1_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/idle1_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/idle1_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/idle2_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/idle2_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/idle2_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/light_backstab2_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_backstab2_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_backstab2_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/light_backstab_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_backstab_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_backstab_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/light_hit1_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_hit1_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_hit1_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/light_hit2_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_hit2_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_hit2_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/light_miss1_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_miss1_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_miss1_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/light_miss2_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_miss2_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/light_miss2_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/lookat01_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/lookat01_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/lookat01_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/lookat02_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/lookat02_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/lookat02_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_butterfly/lookat03_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/lookat03_butterfly.vnmclip", "animation/anims/legacymdl/knife/knife_butterfly/lookat03_butterfly.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/draw2_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/draw2_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/draw2_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/draw_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/draw_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/draw_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/heavy_backstab_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/heavy_backstab_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/heavy_backstab_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/heavy_hit1_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/heavy_hit1_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/heavy_hit1_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/heavy_miss1_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/heavy_miss1_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/heavy_miss1_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/idle1_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/idle1_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/idle1_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/idle2_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/idle2_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/idle2_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/light_backstab2_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_backstab2_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_backstab2_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/light_backstab_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_backstab_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_backstab_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/light_hit1_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_hit1_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_hit1_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/light_hit2_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_hit2_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_hit2_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/light_miss1_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_miss1_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_miss1_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/light_miss2_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_miss2_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/light_miss2_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/lookat01_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/lookat01_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/lookat01_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_canis/lookat02_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/lookat02_canis.vnmclip", "animation/anims/legacymdl/knife/knife_canis/lookat02_canis.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/draw2_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/draw2_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/draw2_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/draw_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/draw_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/draw_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/heavy_backstab_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/heavy_backstab_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/heavy_backstab_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/heavy_hit1_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/heavy_hit1_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/heavy_hit1_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/heavy_miss1_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/heavy_miss1_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/heavy_miss1_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/idle1_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/idle1_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/idle1_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/idle2_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/idle2_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/idle2_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/light_backstab2_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_backstab2_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_backstab2_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/light_backstab_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_backstab_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_backstab_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/light_hit1_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_hit1_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_hit1_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/light_hit2_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_hit2_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_hit2_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/light_miss1_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_miss1_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_miss1_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/light_miss2_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_miss2_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/light_miss2_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/lookat01_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/lookat01_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/lookat01_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_cord/lookat02_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/lookat02_cord.vnmclip", "animation/anims/legacymdl/knife/knife_cord/lookat02_cord.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/draw_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/draw_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/draw_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/heavy_backstab_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/heavy_backstab_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/heavy_backstab_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/heavy_hit1_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/heavy_hit1_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/heavy_hit1_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/heavy_miss1_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/heavy_miss1_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/heavy_miss1_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/idle1_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/idle1_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/idle1_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/idle2_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/idle2_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/idle2_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/light_backstab2_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_backstab2_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_backstab2_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/light_backstab_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_backstab_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_backstab_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/light_hit1_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_hit1_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_hit1_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/light_hit2_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_hit2_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_hit2_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/light_miss1_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_miss1_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_miss1_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/light_miss2_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_miss2_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/light_miss2_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/lookat01_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat01_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat01_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/lookat01_draw_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat01_draw_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat01_draw_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/lookat01_transfix_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat01_transfix_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat01_transfix_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/lookat02_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat02_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat02_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/lookat02_draw_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat02_draw_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat02_draw_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/lookat02_transfix_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat02_transfix_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat02_transfix_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_css/lookat02_transfixcancel_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat02_transfixcancel_css.vnmclip", "animation/anims/legacymdl/knife/knife_css/lookat02_transfixcancel_css.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/draw_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/draw_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/draw_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/heavy_backstab_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/heavy_backstab_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/heavy_backstab_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/heavy_hit1_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/heavy_hit1_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/heavy_hit1_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/heavy_miss1_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/heavy_miss1_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/heavy_miss1_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/idle2_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/idle2_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/idle2_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/idle_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/idle_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/idle_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/light_backstab2_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_backstab2_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_backstab2_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/light_backstab_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_backstab_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_backstab_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/light_hit1_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_hit1_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_hit1_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/light_hit2_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_hit2_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_hit2_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/light_miss1_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_miss1_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_miss1_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/light_miss2_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_miss2_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/light_miss2_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_default_t/lookat01_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/lookat01_default_t.vnmclip", "animation/anims/legacymdl/knife/knife_default_t/lookat01_default_t.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/draw_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/draw_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/draw_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/heavy_backstab_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/heavy_backstab_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/heavy_backstab_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/heavy_hit1_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/heavy_hit1_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/heavy_hit1_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/heavy_miss1_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/heavy_miss1_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/heavy_miss1_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/idle1_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/idle1_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/idle1_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/light_backstab2_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_backstab2_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_backstab2_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/light_backstab_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_backstab_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_backstab_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/light_hit1_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_hit1_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_hit1_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/light_hit2_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_hit2_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_hit2_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/light_miss1_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_miss1_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_miss1_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/light_miss2_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_miss2_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/light_miss2_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/lookat01_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/lookat01_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/lookat01_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_falchion/lookat02_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/lookat02_falchion.vnmclip", "animation/anims/legacymdl/knife/knife_falchion/lookat02_falchion.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/draw_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/draw_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/draw_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/heavy_backstab_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/heavy_backstab_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/heavy_backstab_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/heavy_hit1_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/heavy_hit1_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/heavy_hit1_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/heavy_miss1_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/heavy_miss1_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/heavy_miss1_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/idle1_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/idle1_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/idle1_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/idle2_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/idle2_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/idle2_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/light_backstab2_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_backstab2_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_backstab2_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/light_backstab_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_backstab_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_backstab_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/light_hit1_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_hit1_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_hit1_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/light_hit2_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_hit2_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_hit2_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/light_miss1_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_miss1_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_miss1_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/light_miss2_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_miss2_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/light_miss2_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/lookat01_draw_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/lookat01_draw_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/lookat01_draw_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_flip/lookat01_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/lookat01_flip.vnmclip", "animation/anims/legacymdl/knife/knife_flip/lookat01_flip.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/draw_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/draw_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/draw_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/heavy_backstab_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/heavy_backstab_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/heavy_backstab_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/heavy_hit1_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/heavy_hit1_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/heavy_hit1_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/heavy_miss1_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/heavy_miss1_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/heavy_miss1_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/idle1_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/idle1_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/idle1_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/idle2_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/idle2_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/idle2_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/light_backstab2_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_backstab2_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_backstab2_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/light_backstab_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_backstab_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_backstab_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/light_hit1_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_hit1_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_hit1_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/light_hit2_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_hit2_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_hit2_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/light_miss1_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_miss1_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_miss1_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/light_miss2_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_miss2_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/light_miss2_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_gut/lookat01_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/lookat01_gut.vnmclip", "animation/anims/legacymdl/knife/knife_gut/lookat01_gut.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/draw_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/draw_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/draw_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/heavy_backstab_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/heavy_backstab_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/heavy_backstab_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/heavy_hit1_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/heavy_hit1_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/heavy_hit1_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/heavy_miss1_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/heavy_miss1_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/heavy_miss1_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/idle1_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/idle1_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/idle1_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/idle2_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/idle2_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/idle2_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/light_backstab2_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_backstab2_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_backstab2_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/light_backstab_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_backstab_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_backstab_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/light_hit1_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_hit1_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_hit1_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/light_hit2_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_hit2_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_hit2_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/light_miss1_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_miss1_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_miss1_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/light_miss2_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_miss2_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/light_miss2_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_karambit/lookat01_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/lookat01_karambit.vnmclip", "animation/anims/legacymdl/knife/knife_karambit/lookat01_karambit.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/draw_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/draw_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/draw_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/heavy_backstab_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/heavy_backstab_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/heavy_backstab_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/heavy_hit1_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/heavy_hit1_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/heavy_hit1_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/heavy_miss1_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/heavy_miss1_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/heavy_miss1_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/idle1_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/idle1_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/idle1_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/idle2_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/idle2_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/idle2_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/light_backstab2_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_backstab2_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_backstab2_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/light_backstab_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_backstab_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_backstab_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/light_hit1_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_hit1_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_hit1_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/light_hit2_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_hit2_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_hit2_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/light_miss1_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_miss1_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_miss1_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/light_miss2_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_miss2_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/light_miss2_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/lookat01_draw_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/lookat01_draw_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/lookat01_draw_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_m9/lookat01_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/lookat01_m9.vnmclip", "animation/anims/legacymdl/knife/knife_m9/lookat01_m9.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/draw_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/draw_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/draw_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/heavy_backstab_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/heavy_backstab_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/heavy_backstab_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/heavy_miss1_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/heavy_miss1_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/heavy_miss1_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/idle1_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/idle1_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/idle1_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/idle2_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/idle2_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/idle2_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/light_backstab2_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_backstab2_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_backstab2_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/light_backstab_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_backstab_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_backstab_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/light_hit1_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_hit1_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_hit1_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/light_hit2_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_hit2_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_hit2_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/light_miss1_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_miss1_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_miss1_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/light_miss2_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_miss2_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/light_miss2_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_navaja/lookat01_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/lookat01_navaja.vnmclip", "animation/anims/legacymdl/knife/knife_navaja/lookat01_navaja.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/draw2_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/draw2_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/draw2_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/draw_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/draw_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/draw_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/heavy_backstab_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/heavy_backstab_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/heavy_backstab_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/heavy_hit1_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/heavy_hit1_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/heavy_hit1_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/heavy_miss1_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/heavy_miss1_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/heavy_miss1_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/idle1_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/idle1_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/idle1_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/idle2_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/idle2_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/idle2_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/light_backstab2_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_backstab2_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_backstab2_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/light_backstab_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_backstab_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_backstab_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/light_hit1_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_hit1_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_hit1_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/light_hit2_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_hit2_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_hit2_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/light_miss1_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_miss1_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_miss1_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/light_miss2_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_miss2_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/light_miss2_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/lookat01_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/lookat01_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/lookat01_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_outdoor/lookat02_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/lookat02_outdoor.vnmclip", "animation/anims/legacymdl/knife/knife_outdoor/lookat02_outdoor.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/draw_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/draw_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/draw_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/heavy_backstab_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/heavy_backstab_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/heavy_backstab_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/heavy_hit1_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/heavy_hit1_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/heavy_hit1_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/heavy_miss1_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/heavy_miss1_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/heavy_miss1_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/idle1_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/idle1_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/idle1_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/light_backstab2_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_backstab2_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_backstab2_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/light_backstab_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_backstab_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_backstab_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/light_hit1_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_hit1_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_hit1_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/light_hit2_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_hit2_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_hit2_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/light_miss1_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_miss1_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_miss1_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/light_miss2_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_miss2_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/light_miss2_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_push/lookat01_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/lookat01_push.vnmclip", "animation/anims/legacymdl/knife/knife_push/lookat01_push.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/draw2_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/draw2_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/draw2_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/draw_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/draw_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/draw_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/heavy_backstab_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/heavy_backstab_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/heavy_backstab_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/heavy_hit1_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/heavy_hit1_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/heavy_hit1_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/heavy_miss1_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/heavy_miss1_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/heavy_miss1_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/idle1_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/idle1_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/idle1_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/idle2_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/idle2_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/idle2_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/light_backstab2_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_backstab2_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_backstab2_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/light_backstab_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_backstab_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_backstab_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/light_hit1_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_hit1_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_hit1_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/light_hit2_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_hit2_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_hit2_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/light_miss1_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_miss1_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_miss1_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/light_miss2_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_miss2_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/light_miss2_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/lookat01_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/lookat01_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/lookat01_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_skeleton/lookat02_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/lookat02_skeleton.vnmclip", "animation/anims/legacymdl/knife/knife_skeleton/lookat02_skeleton.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/draw_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/draw_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/draw_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/heavy_backstab_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/heavy_backstab_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/heavy_backstab_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/heavy_hit1_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/heavy_hit1_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/heavy_hit1_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/heavy_miss1_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/heavy_miss1_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/heavy_miss1_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/idle1_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/idle1_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/idle1_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/idle2_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/idle2_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/idle2_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/light_backstab2_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_backstab2_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_backstab2_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/light_backstab_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_backstab_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_backstab_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/light_hit1_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_hit1_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_hit1_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/light_hit2_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_hit2_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_hit2_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/light_miss1_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_miss1_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_miss1_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/light_miss2_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_miss2_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/light_miss2_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/lookat01_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/lookat01_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/lookat01_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_stiletto/lookat02_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/lookat02_stiletto.vnmclip", "animation/anims/legacymdl/knife/knife_stiletto/lookat02_stiletto.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/draw_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/draw_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/draw_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/heavy_backstab_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/heavy_backstab_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/heavy_backstab_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/heavy_hit1_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/heavy_hit1_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/heavy_hit1_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/heavy_miss1_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/heavy_miss1_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/heavy_miss1_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/idle1_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/idle1_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/idle1_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/idle2_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/idle2_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/idle2_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/light_backstab2_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_backstab2_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_backstab2_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/light_backstab_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_backstab_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_backstab_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/light_hit1_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_hit1_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_hit1_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/light_hit2_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_hit2_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_hit2_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/light_miss1_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_miss1_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_miss1_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/light_miss2_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_miss2_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/light_miss2_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/lookat01_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/lookat01_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/lookat01_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_talon/lookat02_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/lookat02_talon.vnmclip", "animation/anims/legacymdl/knife/knife_talon/lookat02_talon.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/draw2_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/draw2_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/draw2_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/draw_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/draw_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/draw_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/heavy_backstab_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/heavy_backstab_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/heavy_backstab_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/heavy_hit1_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/heavy_hit1_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/heavy_hit1_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/heavy_miss1_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/heavy_miss1_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/heavy_miss1_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/idle1_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/idle1_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/idle1_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/idle2_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/idle2_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/idle2_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/light_backstab2_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_backstab2_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_backstab2_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/light_backstab_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_backstab_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_backstab_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/light_hit1_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_hit1_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_hit1_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/light_hit2_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_hit2_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_hit2_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/light_miss1_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_miss1_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_miss1_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/light_miss2_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_miss2_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/light_miss2_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/lookat01_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/lookat01_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/lookat01_ursus.vnmclip" },
		{ "animation/anims/viewmodel/knife/knife_ursus/lookat02_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/lookat02_ursus.vnmclip", "animation/anims/legacymdl/knife/knife_ursus/lookat02_ursus.vnmclip" },
		{ "animation/anims/viewmodel/pistol/_default_pistol/draw_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/draw_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/draw_pistol.vnmclip" },
		{ "animation/anims/viewmodel/pistol/_default_pistol/idle_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/idle_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/idle_pistol.vnmclip" },
		{ "animation/anims/viewmodel/pistol/_default_pistol/lookat01_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/lookat01_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/lookat01_pistol.vnmclip" },
		{ "animation/anims/viewmodel/pistol/_default_pistol/shoot1_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/shoot1_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/shoot1_pistol.vnmclip" },
		{ "animation/anims/viewmodel/pistol/_default_pistol/shoot_empty_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/shoot_empty_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/shoot_empty_pistol.vnmclip" },
		{ "animation/anims/viewmodel/pistol/_default_pistol/silencer_attach_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/silencer_attach_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/silencer_attach_pistol.vnmclip" },
		{ "animation/anims/viewmodel/pistol/_default_pistol/silencer_detach_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/silencer_detach_pistol.vnmclip", "animation/anims/legacymdl/pistol/_default_pistol/silencer_detach_pistol.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_cz75a/draw2_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/draw2_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/draw2_cz75a.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_cz75a/draw_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/draw_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/draw_cz75a.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_cz75a/idle_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/idle_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/idle_cz75a.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_cz75a/lookat01_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/lookat01_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/lookat01_cz75a.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_cz75a/reload2_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/reload2_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/reload2_cz75a.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_cz75a/reload2_empty_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/reload2_empty_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/reload2_empty_cz75a.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_cz75a/reload_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/reload_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/reload_cz75a.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_cz75a/reload_empty_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/reload_empty_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/reload_empty_cz75a.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_cz75a/shoot1_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/shoot1_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/shoot1_cz75a.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_cz75a/shoot_empty_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/shoot_empty_cz75a.vnmclip", "animation/anims/legacymdl/pistol/pistol_cz75a/shoot_empty_cz75a.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_deagle/draw_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/draw_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/draw_deagle.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_deagle/idle_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/idle_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/idle_deagle.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_deagle/lookat01_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/lookat01_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/lookat01_deagle.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_deagle/lookat02_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/lookat02_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/lookat02_deagle.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_deagle/reload_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/reload_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/reload_deagle.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_deagle/reload_empty_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/reload_empty_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/reload_empty_deagle.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_deagle/shoot1_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/shoot1_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/shoot1_deagle.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_deagle/shoot_empty_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/shoot_empty_deagle.vnmclip", "animation/anims/legacymdl/pistol/pistol_deagle/shoot_empty_deagle.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_elite/draw_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/draw_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/draw_elite.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_elite/idle_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/idle_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/idle_elite.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_elite/idle_leftempty_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/idle_leftempty_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/idle_leftempty_elite.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_elite/idle_leftrightempty_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/idle_leftrightempty_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/idle_leftrightempty_elite.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_elite/lookat01_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/lookat01_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/lookat01_elite.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_elite/reload_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/reload_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/reload_elite.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_elite/shoot_left1_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/shoot_left1_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/shoot_left1_elite.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_elite/shoot_leftlast_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/shoot_leftlast_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/shoot_leftlast_elite.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_elite/shoot_right1_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/shoot_right1_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/shoot_right1_elite.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_elite/shoot_rightlast_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/shoot_rightlast_elite.vnmclip", "animation/anims/legacymdl/pistol/pistol_elite/shoot_rightlast_elite.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_fiveseven/draw_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/draw_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/draw_fiveseven.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_fiveseven/idle_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/idle_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/idle_fiveseven.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_fiveseven/lookat01_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/lookat01_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/lookat01_fiveseven.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_fiveseven/reload_empty_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/reload_empty_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/reload_empty_fiveseven.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_fiveseven/reload_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/reload_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/reload_fiveseven.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_fiveseven/shoot1_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/shoot1_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/shoot1_fiveseven.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_fiveseven/shoot_empty_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/shoot_empty_fiveseven.vnmclip", "animation/anims/legacymdl/pistol/pistol_fiveseven/shoot_empty_fiveseven.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_hkp2000/draw_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/draw_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/draw_hkp.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_hkp2000/idle_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/idle_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/idle_hkp.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_hkp2000/lookat01_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/lookat01_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/lookat01_hkp.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_hkp2000/reload_empty_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/reload_empty_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/reload_empty_hkp.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_hkp2000/reload_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/reload_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/reload_hkp.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_hkp2000/shoot1_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/shoot1_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/shoot1_hkp.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_hkp2000/shoot_empty_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/shoot_empty_hkp.vnmclip", "animation/anims/legacymdl/pistol/pistol_hkp2000/shoot_empty_hkp.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_p250/draw_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/draw_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/draw_p250.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_p250/idle_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/idle_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/idle_p250.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_p250/lookat01_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/lookat01_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/lookat01_p250.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_p250/reload_empty_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/reload_empty_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/reload_empty_p250.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_p250/reload_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/reload_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/reload_p250.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_p250/shoot1_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/shoot1_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/shoot1_p250.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_p250/shoot_empty_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/shoot_empty_p250.vnmclip", "animation/anims/legacymdl/pistol/pistol_p250/shoot_empty_p250.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_revolver/draw_2_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/draw_2_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/draw_2_revolver.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_revolver/draw_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/draw_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/draw_revolver.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_revolver/dryfire_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/dryfire_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/dryfire_revolver.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_revolver/idle_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/idle_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/idle_revolver.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_revolver/lookat01_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/lookat01_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/lookat01_revolver.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_revolver/prepare_shoot_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/prepare_shoot_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/prepare_shoot_revolver.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_revolver/reload_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/reload_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/reload_revolver.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_revolver/shoot1_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/shoot1_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/shoot1_revolver.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_revolver/shoot_alt1_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/shoot_alt1_revolver.vnmclip", "animation/anims/legacymdl/pistol/pistol_revolver/shoot_alt1_revolver.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_taser/draw_taser.vnmclip", "animation/anims/legacymdl/pistol/pistol_taser/draw_taser.vnmclip", "animation/anims/legacymdl/pistol/pistol_taser/draw_taser.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_taser/idle_taser.vnmclip", "animation/anims/legacymdl/pistol/pistol_taser/idle_taser.vnmclip", "animation/anims/legacymdl/pistol/pistol_taser/idle_taser.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_taser/shoot1_taser.vnmclip", "animation/anims/legacymdl/pistol/pistol_taser/shoot1_taser.vnmclip", "animation/anims/legacymdl/pistol/pistol_taser/shoot1_taser.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_tec9/draw_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/draw_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/draw_tec9.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_tec9/idle_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/idle_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/idle_tec9.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_tec9/lookat01_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/lookat01_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/lookat01_tec9.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_tec9/reload_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/reload_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/reload_tec9.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_tec9/shoot1_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/shoot1_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/shoot1_tec9.vnmclip" },
		{ "animation/anims/viewmodel/pistol/pistol_tec9/shoot_empty_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/shoot_empty_tec9.vnmclip", "animation/anims/legacymdl/pistol/pistol_tec9/shoot_empty_tec9.vnmclip" },
		{ "animation/anims/viewmodel/rifle/_default_rifle/draw_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/draw_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/draw_rifle.vnmclip" },
		{ "animation/anims/viewmodel/rifle/_default_rifle/idle_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/idle_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/idle_rifle.vnmclip" },
		{ "animation/anims/viewmodel/rifle/_default_rifle/lookat01_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/lookat01_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/lookat01_rifle.vnmclip" },
		{ "animation/anims/viewmodel/rifle/_default_rifle/reload_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/reload_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/reload_rifle.vnmclip" },
		{ "animation/anims/viewmodel/rifle/_default_rifle/shoot1_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/shoot1_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/shoot1_rifle.vnmclip" },
		{ "animation/anims/viewmodel/rifle/_default_rifle/silencer_attach_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/silencer_attach_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/silencer_attach_rifle.vnmclip" },
		{ "animation/anims/viewmodel/rifle/_default_rifle/silencer_detach_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/silencer_detach_rifle.vnmclip", "animation/anims/legacymdl/rifle/_default_rifle/silencer_detach_rifle.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ak/draw_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/draw_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/draw_ak.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ak/idle_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/idle_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/idle_ak.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ak/lookat01_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat01_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat01_ak.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ak/lookat01_draw_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat01_draw_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat01_draw_ak.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ak/lookat01_transfix_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat01_transfix_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat01_transfix_ak.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ak/lookat03_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat03_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat03_ak.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ak/lookat03_draw_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat03_draw_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat03_draw_ak.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ak/lookat03_transfix_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat03_transfix_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/lookat03_transfix_ak.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ak/reload_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/reload_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/reload_ak.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ak/shoot1_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/shoot1_ak.vnmclip", "animation/anims/legacymdl/rifle/rifle_ak/shoot1_ak.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_aug/draw_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/draw_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/draw_aug.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_aug/idle_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/idle_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/idle_aug.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_aug/ironsight_fidget_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/ironsight_fidget_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/ironsight_fidget_aug.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_aug/ironsight_shoot_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/ironsight_shoot_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/ironsight_shoot_aug.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_aug/lookat01_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/lookat01_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/lookat01_aug.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_aug/lookat01_draw_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/lookat01_draw_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/lookat01_draw_aug.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_aug/reload_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/reload_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/reload_aug.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_aug/shoot1_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/shoot1_aug.vnmclip", "animation/anims/legacymdl/rifle/rifle_aug/shoot1_aug.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_awp/draw_awp.vnmclip", "animation/anims/legacymdl/rifle/rifle_awp/draw_awp.vnmclip", "animation/anims/legacymdl/rifle/rifle_awp/draw_awp.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_awp/idle_awp.vnmclip", "animation/anims/legacymdl/rifle/rifle_awp/idle_awp.vnmclip", "animation/anims/legacymdl/rifle/rifle_awp/idle_awp.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_awp/lookat01_awp.vnmclip", "animation/anims/legacymdl/rifle/rifle_awp/lookat01_awp.vnmclip", "animation/anims/legacymdl/rifle/rifle_awp/lookat01_awp.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_awp/reload_awp.vnmclip", "animation/anims/legacymdl/rifle/rifle_awp/reload_awp.vnmclip", "animation/anims/legacymdl/rifle/rifle_awp/reload_awp.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_awp/shoot1_awp.vnmclip", "animation/anims/legacymdl/rifle/rifle_awp/shoot1_awp.vnmclip", "animation/anims/legacymdl/rifle/rifle_awp/shoot1_awp.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_bizon/draw_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/draw_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/draw_bizon.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_bizon/idle_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/idle_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/idle_bizon.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_bizon/lookat01_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/lookat01_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/lookat01_bizon.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_bizon/lookat01_draw_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/lookat01_draw_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/lookat01_draw_bizon.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_bizon/lookat01_transfix_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/lookat01_transfix_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/lookat01_transfix_bizon.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_bizon/reload_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/reload_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/reload_bizon.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_bizon/shoot1_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/shoot1_bizon.vnmclip", "animation/anims/legacymdl/rifle/rifle_bizon/shoot1_bizon.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_famas/draw_famas.vnmclip", "animation/anims/legacymdl/rifle/rifle_famas/draw_famas.vnmclip", "animation/anims/legacymdl/rifle/rifle_famas/draw_famas.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_famas/idle_famas.vnmclip", "animation/anims/legacymdl/rifle/rifle_famas/idle_famas.vnmclip", "animation/anims/legacymdl/rifle/rifle_famas/idle_famas.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_famas/lookat01_famas.vnmclip", "animation/anims/legacymdl/rifle/rifle_famas/lookat01_famas.vnmclip", "animation/anims/legacymdl/rifle/rifle_famas/lookat01_famas.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_famas/reload_famas.vnmclip", "animation/anims/legacymdl/rifle/rifle_famas/reload_famas.vnmclip", "animation/anims/legacymdl/rifle/rifle_famas/reload_famas.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_famas/shoot1_famas.vnmclip", "animation/anims/legacymdl/rifle/rifle_famas/shoot1_famas.vnmclip", "animation/anims/legacymdl/rifle/rifle_famas/shoot1_famas.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_g3sg1/draw_g3sg1.vnmclip", "animation/anims/legacymdl/rifle/rifle_g3sg1/draw_g3sg1.vnmclip", "animation/anims/legacymdl/rifle/rifle_g3sg1/draw_g3sg1.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_g3sg1/idle1_g3sg1.vnmclip", "animation/anims/legacymdl/rifle/rifle_g3sg1/idle1_g3sg1.vnmclip", "animation/anims/legacymdl/rifle/rifle_g3sg1/idle1_g3sg1.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_g3sg1/lookat01_g3sg1.vnmclip", "animation/anims/legacymdl/rifle/rifle_g3sg1/lookat01_g3sg1.vnmclip", "animation/anims/legacymdl/rifle/rifle_g3sg1/lookat01_g3sg1.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_g3sg1/reload_g3sg1.vnmclip", "animation/anims/legacymdl/rifle/rifle_g3sg1/reload_g3sg1.vnmclip", "animation/anims/legacymdl/rifle/rifle_g3sg1/reload_g3sg1.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_g3sg1/shoot1_g3sg1.vnmclip", "animation/anims/legacymdl/rifle/rifle_g3sg1/shoot1_g3sg1.vnmclip", "animation/anims/legacymdl/rifle/rifle_g3sg1/shoot1_g3sg1.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_galilar/draw_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/draw_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/draw_galilar.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_galilar/idle_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/idle_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/idle_galilar.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_galilar/lookat01_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/lookat01_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/lookat01_galilar.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_galilar/lookat01_transfix_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/lookat01_transfix_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/lookat01_transfix_galilar.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_galilar/reload_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/reload_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/reload_galilar.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_galilar/shoot1_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/shoot1_galilar.vnmclip", "animation/anims/legacymdl/rifle/rifle_galilar/shoot1_galilar.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_m249/draw_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/draw_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/draw_m249.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_m249/idle1_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/idle1_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/idle1_m249.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_m249/idle_from_activity_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/idle_from_activity_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/idle_from_activity_m249.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_m249/lookat01_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/lookat01_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/lookat01_m249.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_m249/reload_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/reload_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/reload_m249.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_m249/shoot1_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/shoot1_m249.vnmclip", "animation/anims/legacymdl/rifle/rifle_m249/shoot1_m249.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_m4a4/draw_m4a4.vnmclip", "animation/anims/legacymdl/rifle/rifle_m4a4/draw_m4a4.vnmclip", "animation/anims/legacymdl/rifle/rifle_m4a4/draw_m4a4.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_m4a4/idle_m4a4.vnmclip", "animation/anims/legacymdl/rifle/rifle_m4a4/idle_m4a4.vnmclip", "animation/anims/legacymdl/rifle/rifle_m4a4/idle_m4a4.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_m4a4/lookat01_m4a4.vnmclip", "animation/anims/legacymdl/rifle/rifle_m4a4/lookat01_m4a4.vnmclip", "animation/anims/legacymdl/rifle/rifle_m4a4/lookat01_m4a4.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_m4a4/reload_m4a4.vnmclip", "animation/anims/legacymdl/rifle/rifle_m4a4/reload_m4a4.vnmclip", "animation/anims/legacymdl/rifle/rifle_m4a4/reload_m4a4.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_m4a4/shoot1_m4a4.vnmclip", "animation/anims/legacymdl/rifle/rifle_m4a4/shoot1_m4a4.vnmclip", "animation/anims/legacymdl/rifle/rifle_m4a4/shoot1_m4a4.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mac10/draw_mac10.vnmclip", "animation/anims/legacymdl/rifle/rifle_mac10/draw_mac10.vnmclip", "animation/anims/legacymdl/rifle/rifle_mac10/draw_mac10.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mac10/idle_mac10.vnmclip", "animation/anims/legacymdl/rifle/rifle_mac10/idle_mac10.vnmclip", "animation/anims/legacymdl/rifle/rifle_mac10/idle_mac10.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mac10/lookat01_mac10.vnmclip", "animation/anims/legacymdl/rifle/rifle_mac10/lookat01_mac10.vnmclip", "animation/anims/legacymdl/rifle/rifle_mac10/lookat01_mac10.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mac10/reload_mac10.vnmclip", "animation/anims/legacymdl/rifle/rifle_mac10/reload_mac10.vnmclip", "animation/anims/legacymdl/rifle/rifle_mac10/reload_mac10.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mac10/shoot1_mac10.vnmclip", "animation/anims/legacymdl/rifle/rifle_mac10/shoot1_mac10.vnmclip", "animation/anims/legacymdl/rifle/rifle_mac10/shoot1_mac10.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mag7/draw_mag7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mag7/draw_mag7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mag7/draw_mag7.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mag7/idle_mag7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mag7/idle_mag7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mag7/idle_mag7.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mag7/lookat01_mag7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mag7/lookat01_mag7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mag7/lookat01_mag7.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mag7/reload_mag7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mag7/reload_mag7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mag7/reload_mag7.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mag7/shoot1_mag7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mag7/shoot1_mag7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mag7/shoot1_mag7.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp5sd/draw2_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/draw2_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/draw2_mp5sd.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp5sd/draw_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/draw_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/draw_mp5sd.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp5sd/idle_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/idle_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/idle_mp5sd.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp5sd/lookat01_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/lookat01_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/lookat01_mp5sd.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp5sd/reload_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/reload_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/reload_mp5sd.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp5sd/shoot1_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/shoot1_mp5sd.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp5sd/shoot1_mp5sd.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp7/draw_mp7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp7/draw_mp7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp7/draw_mp7.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp7/idle_mp7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp7/idle_mp7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp7/idle_mp7.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp7/lookat01_mp7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp7/lookat01_mp7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp7/lookat01_mp7.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp7/reload_mp7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp7/reload_mp7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp7/reload_mp7.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp7/shoot1_mp7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp7/shoot1_mp7.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp7/shoot1_mp7.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp9/draw_mp9.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp9/draw_mp9.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp9/draw_mp9.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp9/idle_mp9.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp9/idle_mp9.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp9/idle_mp9.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp9/lookat01_mp9.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp9/lookat01_mp9.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp9/lookat01_mp9.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp9/reload_mp9.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp9/reload_mp9.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp9/reload_mp9.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_mp9/shoot1_mp9.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp9/shoot1_mp9.vnmclip", "animation/anims/legacymdl/rifle/rifle_mp9/shoot1_mp9.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_negev/draw_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/draw_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/draw_negev.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_negev/idle_from_activity_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/idle_from_activity_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/idle_from_activity_negev.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_negev/idle_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/idle_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/idle_negev.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_negev/lookat01_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/lookat01_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/lookat01_negev.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_negev/reload_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/reload_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/reload_negev.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_negev/shoot1_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/shoot1_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/shoot1_negev.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_negev/shoot_empty_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/shoot_empty_negev.vnmclip", "animation/anims/legacymdl/rifle/rifle_negev/shoot_empty_negev.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_nova/draw_nova.vnmclip", "animation/anims/legacymdl/rifle/rifle_nova/draw_nova.vnmclip", "animation/anims/legacymdl/rifle/rifle_nova/draw_nova.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_nova/idle_nova.vnmclip", "animation/anims/legacymdl/rifle/rifle_nova/idle_nova.vnmclip", "animation/anims/legacymdl/rifle/rifle_nova/idle_nova.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_nova/lookat01_nova.vnmclip", "animation/anims/legacymdl/rifle/rifle_nova/lookat01_nova.vnmclip", "animation/anims/legacymdl/rifle/rifle_nova/lookat01_nova.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_nova/reload_nova.vnmclip", "animation/anims/legacymdl/rifle/rifle_nova/reload_nova.vnmclip", "animation/anims/legacymdl/rifle/rifle_nova/reload_nova.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_nova/shoot1_nova.vnmclip", "animation/anims/legacymdl/rifle/rifle_nova/shoot1_nova.vnmclip", "animation/anims/legacymdl/rifle/rifle_nova/shoot1_nova.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_p90/draw_p90.vnmclip", "animation/anims/legacymdl/rifle/rifle_p90/draw_p90.vnmclip", "animation/anims/legacymdl/rifle/rifle_p90/draw_p90.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_p90/idle_p90.vnmclip", "animation/anims/legacymdl/rifle/rifle_p90/idle_p90.vnmclip", "animation/anims/legacymdl/rifle/rifle_p90/idle_p90.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_p90/lookat01_p90.vnmclip", "animation/anims/legacymdl/rifle/rifle_p90/lookat01_p90.vnmclip", "animation/anims/legacymdl/rifle/rifle_p90/lookat01_p90.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_p90/reload_p90.vnmclip", "animation/anims/legacymdl/rifle/rifle_p90/reload_p90.vnmclip", "animation/anims/legacymdl/rifle/rifle_p90/reload_p90.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_p90/shoot1_p90.vnmclip", "animation/anims/legacymdl/rifle/rifle_p90/shoot1_p90.vnmclip", "animation/anims/legacymdl/rifle/rifle_p90/shoot1_p90.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sawedoff/draw_sawedoff.vnmclip", "animation/anims/legacymdl/rifle/rifle_sawedoff/draw_sawedoff.vnmclip", "animation/anims/legacymdl/rifle/rifle_sawedoff/draw_sawedoff.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sawedoff/idle_sawedoff.vnmclip", "animation/anims/legacymdl/rifle/rifle_sawedoff/idle_sawedoff.vnmclip", "animation/anims/legacymdl/rifle/rifle_sawedoff/idle_sawedoff.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sawedoff/lookat01_sawedoff.vnmclip", "animation/anims/legacymdl/rifle/rifle_sawedoff/lookat01_sawedoff.vnmclip", "animation/anims/legacymdl/rifle/rifle_sawedoff/lookat01_sawedoff.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sawedoff/reload_sawedoff.vnmclip", "animation/anims/legacymdl/rifle/rifle_sawedoff/reload_sawedoff.vnmclip", "animation/anims/legacymdl/rifle/rifle_sawedoff/reload_sawedoff.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sawedoff/shoot1_sawedoff.vnmclip", "animation/anims/legacymdl/rifle/rifle_sawedoff/shoot1_sawedoff.vnmclip", "animation/anims/legacymdl/rifle/rifle_sawedoff/shoot1_sawedoff.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_scar20/draw_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/draw_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/draw_scar20.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_scar20/idle_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/idle_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/idle_scar20.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_scar20/lookat01_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/lookat01_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/lookat01_scar20.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_scar20/reload_empty_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/reload_empty_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/reload_empty_scar20.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_scar20/reload_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/reload_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/reload_scar20.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_scar20/shoot1_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/shoot1_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/shoot1_scar20.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_scar20/shoot_empty_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/shoot_empty_scar20.vnmclip", "animation/anims/legacymdl/rifle/rifle_scar20/shoot_empty_scar20.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sg556/draw_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/draw_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/draw_sg556.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sg556/idle_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/idle_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/idle_sg556.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sg556/ironsight_fidget_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/ironsight_fidget_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/ironsight_fidget_sg556.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sg556/ironsight_shoot_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/ironsight_shoot_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/ironsight_shoot_sg556.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sg556/lookat01_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/lookat01_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/lookat01_sg556.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sg556/reload_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/reload_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/reload_sg556.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_sg556/shoot1_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/shoot1_sg556.vnmclip", "animation/anims/legacymdl/rifle/rifle_sg556/shoot1_sg556.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ssg08/draw_ssg08.vnmclip", "animation/anims/legacymdl/rifle/rifle_ssg08/draw_ssg08.vnmclip", "animation/anims/legacymdl/rifle/rifle_ssg08/draw_ssg08.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ssg08/idle_ssg08.vnmclip", "animation/anims/legacymdl/rifle/rifle_ssg08/idle_ssg08.vnmclip", "animation/anims/legacymdl/rifle/rifle_ssg08/idle_ssg08.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ssg08/lookat01_ssg08.vnmclip", "animation/anims/legacymdl/rifle/rifle_ssg08/lookat01_ssg08.vnmclip", "animation/anims/legacymdl/rifle/rifle_ssg08/lookat01_ssg08.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ssg08/reload_ssg08.vnmclip", "animation/anims/legacymdl/rifle/rifle_ssg08/reload_ssg08.vnmclip", "animation/anims/legacymdl/rifle/rifle_ssg08/reload_ssg08.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ssg08/shoot1_ssg08.vnmclip", "animation/anims/legacymdl/rifle/rifle_ssg08/shoot1_ssg08.vnmclip", "animation/anims/legacymdl/rifle/rifle_ssg08/shoot1_ssg08.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ump45/draw_ump45.vnmclip", "animation/anims/legacymdl/rifle/rifle_ump45/draw_ump45.vnmclip", "animation/anims/legacymdl/rifle/rifle_ump45/draw_ump45.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ump45/idle_ump45.vnmclip", "animation/anims/legacymdl/rifle/rifle_ump45/idle_ump45.vnmclip", "animation/anims/legacymdl/rifle/rifle_ump45/idle_ump45.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ump45/lookat01_ump45.vnmclip", "animation/anims/legacymdl/rifle/rifle_ump45/lookat01_ump45.vnmclip", "animation/anims/legacymdl/rifle/rifle_ump45/lookat01_ump45.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ump45/reload_ump45.vnmclip", "animation/anims/legacymdl/rifle/rifle_ump45/reload_ump45.vnmclip", "animation/anims/legacymdl/rifle/rifle_ump45/reload_ump45.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_ump45/shoot1_ump45.vnmclip", "animation/anims/legacymdl/rifle/rifle_ump45/shoot1_ump45.vnmclip", "animation/anims/legacymdl/rifle/rifle_ump45/shoot1_ump45.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_xm1014/draw_xm1014.vnmclip", "animation/anims/legacymdl/rifle/rifle_xm1014/draw_xm1014.vnmclip", "animation/anims/legacymdl/rifle/rifle_xm1014/draw_xm1014.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_xm1014/idle_xm1014.vnmclip", "animation/anims/legacymdl/rifle/rifle_xm1014/idle_xm1014.vnmclip", "animation/anims/legacymdl/rifle/rifle_xm1014/idle_xm1014.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_xm1014/lookat01_xm1014.vnmclip", "animation/anims/legacymdl/rifle/rifle_xm1014/lookat01_xm1014.vnmclip", "animation/anims/legacymdl/rifle/rifle_xm1014/lookat01_xm1014.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_xm1014/reload_xm1014.vnmclip", "animation/anims/legacymdl/rifle/rifle_xm1014/reload_xm1014.vnmclip", "animation/anims/legacymdl/rifle/rifle_xm1014/reload_xm1014.vnmclip" },
		{ "animation/anims/viewmodel/rifle/rifle_xm1014/shoot1_xm1014.vnmclip", "animation/anims/legacymdl/rifle/rifle_xm1014/shoot1_xm1014.vnmclip", "animation/anims/legacymdl/rifle/rifle_xm1014/shoot1_xm1014.vnmclip" },
	};
	constexpr int k_anim_pair_count = static_cast< int >( std::size( k_anim_pairs ) );


	constexpr const char* k_anim_dir = "C:\\Nerv-Fix\\anims";
	constexpr const char* k_stock_graph = "animation/graphs/viewmodel/viewmodel.vnmgraph";
	constexpr const char* k_custom_graph = "animation/graphs/viewmodel/botoxroot.vnmgraph";
	constexpr const char* k_check_clip = "animation/anims/viewmodel/pistol/pistol_glock18/idle_glock.vnmclip_c";

	int anim_file_size(void* fs, const char* path)
	{
		auto slot = [fs](std::size_t index) { return (*static_cast<void***>(fs))[index]; };
		using open_t = void* (__fastcall*)(void*, const char*, const char*, const char*);
		using size_t_ = unsigned int(__fastcall*)(void*, void*);
		using close_t = void(__fastcall*)(void*, void*);
		void* const handle = reinterpret_cast<open_t>(slot(13))(fs, path, "rb", nullptr);
		if (!handle)
			return -1;
		const int size = static_cast<int>(reinterpret_cast<size_t_>(slot(18))(fs, handle));
		reinterpret_cast<close_t>(slot(14))(fs, handle);
		return size;
	}

	bool mount_anim_dir()
	{
		static bool s_mounted = false;
		static int s_last_before = -2;
		static int s_last_after = -2;
		if (s_mounted)
			return true;

		void* const fs = g_interfaces ? g_interfaces->m_file_system : nullptr;
		if (!fs) {
			return false;
		}

		auto slot = [fs](std::size_t index) { return (*static_cast<void***>(fs))[index]; };
		using add2_t = char(__fastcall*)(void*, const char*, const char*, int, int, int);
		const int idle_before = anim_file_size(fs, k_check_clip);
		reinterpret_cast<add2_t>(slot(31))(fs, k_anim_dir, "GAME", 0, 0, 0);
		int idle_now = anim_file_size(fs, k_check_clip);
		if (idle_now == idle_before) {
			reinterpret_cast<add2_t>(slot(31))(fs, k_anim_dir, "GAME", 1, 1, 0);
			idle_now = anim_file_size(fs, k_check_clip);
		}

		const bool ok = idle_now != idle_before;
		if (idle_before != s_last_before || idle_now != s_last_after) {
			LOG_INFO("[old_anims] mount %s size %d -> %d", k_anim_dir, idle_before, idle_now);
			s_last_before = idle_before;
			s_last_after = idle_now;
		}
		if (ok)
			s_mounted = true;
		return ok;
	}

	char* find_in_client(const char* needle)
	{
		const HMODULE module = GetModuleHandleA("client.dll");
		if (!module || !needle)
			return nullptr;
		const auto* const dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(module);
		const auto* const nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(reinterpret_cast<const std::uint8_t*>(module) + dos->e_lfanew);
		const std::size_t length = std::strlen(needle);
		const auto* const base = reinterpret_cast<const std::uint8_t*>(module);
		const std::size_t image_size = nt->OptionalHeader.SizeOfImage;
		if (length == 0 || image_size <= length)
			return nullptr;
		for (std::size_t i = 0; i + length < image_size; ++i)
			if (base[i] == 'a' && std::memcmp(base + i, needle, length) == 0)
				return const_cast<char*>(reinterpret_cast<const char*>(base + i));
		return nullptr;
	}

	bool redirect_viewmodel_graph()
	{
		static int s_redirect = 0;
		if (s_redirect == 1)
			return true;

		char* const name = find_in_client(k_stock_graph);
		if (!name) {
			if (find_in_client(k_custom_graph)) {
				s_redirect = 1;
				return true;
			}
			LOG_ERROR("[old_anims] viewmodel graph string not found in client.dll");
			return false;
		}

		char custom[] = "animation/graphs/viewmodel/botoxroot.vnmgraph";
		void* const page = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(name) & ~static_cast<std::uintptr_t>(0xfff));
		DWORD old = 0;
		if (!VirtualProtect(page, 0x1000, PAGE_READWRITE, &old)) {
			LOG_ERROR("[old_anims] VirtualProtect failed for viewmodel graph string");
			return false;
		}
		std::memcpy(name, custom, sizeof(custom));
		DWORD restore = 0;
		VirtualProtect(page, 0x1000, old, &restore);
		const bool ok = std::strcmp(name, custom) == 0;
		LOG_INFO("[old_anims] viewmodel graph redirect %s", ok ? "on" : "OFF");
		if (ok)
			s_redirect = 1;
		return ok;
	}

	void* anim_rs_base()
	{
		static void* const base = []() -> void* {
			const HMODULE module = GetModuleHandleA("resourcesystem.dll");
			return module ? reinterpret_cast<void*>(module) : nullptr;
		}();
		return base;
	}

	void* anim_rs()
	{
		void* const base = anim_rs_base();
		if (!base)
			return nullptr;
		return *reinterpret_cast<void**>(static_cast<char*>(base) + 0x874A0);
	}

	struct anim_manifest_t {
		int m_count;
		int m_pad;
		const char** m_names;
		unsigned char m_block;
		unsigned char m_flag;
		unsigned char m_pad2[6];
		const char* m_ctx;
		int m_neg;
		int m_pad3;
		std::uint64_t m_zero[2];
	};

	void* g_anim_manifest = nullptr;

	bool anim_manifest_load(const char** names, int count)
	{
		void* const rs = anim_rs();
		if (!rs || count <= 0)
			return false;
		const auto vt = *static_cast<void***>(rs);
		if (!vt)
			return false;

		anim_manifest_t m{};
		m.m_count = count;
		m.m_names = names;
		m.m_block = 1;
		m.m_flag = 1;
		m.m_ctx = "nerv legacy viewmodel clips";
		m.m_neg = -1;

		bool ok = false;
		__try {
			using create_t = void* (__fastcall*)(void*, void*);
			void* const manifest = reinterpret_cast<create_t>(vt[22])(rs, &m);
			if (manifest) {
				if (!g_anim_manifest)
					g_anim_manifest = manifest;
				ok = true;
			}
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			ok = false;
		}
		return ok;
	}

	bool load_manifest()
	{
		const char* names[k_anim_pair_count];
		for (int i = 0; i < k_anim_pair_count; ++i)
			names[i] = k_anim_pairs[i].m_legacy;
		const auto t0 = std::chrono::steady_clock::now();
		const bool pack = anim_manifest_load(names, k_anim_pair_count);
		const long long pack_ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
		if (pack) {
			LOG_INFO("[old_anims] legacy clips manifest pack=1 %lld ms", pack_ms);
			return true;
		}
		for (int i = 0; i < k_anim_pair_count; ++i)
			names[i] = k_anim_pairs[i].m_alt;
		const auto t1 = std::chrono::steady_clock::now();
		const bool alt = anim_manifest_load(names, k_anim_pair_count);
		const long long alt_ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t1).count();
		LOG_INFO("[old_anims] legacy clips manifest pack=0 %lld ms alt=%d %lld ms", pack_ms, static_cast<int>(alt), alt_ms);
		return alt;
	}

	struct anim_list_t {
		int m_size;
		int m_pad;
		void** m_items;
		std::uint64_t m_flags;
	};

	bool anim_list(void* base, anim_list_t& out)
	{
		void* const holder = static_cast<char*>(base) + 0x89240;
		void* const obj = *reinterpret_cast<void**>(holder);
		if (!obj)
			return false;
		using list_fn_t = void(__fastcall*)(void*, void*, int);
		const auto fn = *reinterpret_cast<list_fn_t*>(static_cast<char*>(obj) + 0xF8);
		if (!fn)
			return false;
		out = anim_list_t{};
		fn(holder, &out, 2);
		return out.m_items && out.m_size > 0;
	}

	const char* anim_rec_name(const void* rec)
	{
		const auto* const q = static_cast<const std::uint64_t*>(rec);
		const auto* const pp = reinterpret_cast<const std::uint64_t*>(q[1]);
		return reinterpret_cast<const char*>(*pp);
	}

	struct anim_swap_t {
		void* m_stock_rec = nullptr;
		void* m_stock_obj = nullptr;
		void* m_legacy_rec = nullptr;
		void* m_legacy_obj = nullptr;
		int m_writes = 0;
	};

	anim_swap_t g_anim_swap[k_anim_pair_count];
	int g_anim_legacy_state = 0;
	bool g_anim_need_scan = false;
	int g_anim_scan_rounds = 0;

	struct anim_scan_result_t {
		int m_stock = 0;
		int m_legacy = 0;
	};

	void anim_scan(anim_scan_result_t& out)
	{
		out = anim_scan_result_t{};
		void* const base = anim_rs_base();
		if (!base)
			return;
		anim_list_t list{};
		const bool have = anim_list(base, list);
		if (!have || !list.m_items || list.m_size <= 0 || list.m_size > 200000)
			return;
		MEMORY_BASIC_INFORMATION mbi{};
		if (!VirtualQuery(list.m_items, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT)
			return;
		for (int i = 0; i < k_anim_pair_count; ++i) {
			g_anim_swap[i].m_stock_rec = nullptr;
			g_anim_swap[i].m_legacy_rec = nullptr;
		}
		__try {
			for (int i = 0; i < list.m_size; ++i) {
				void* const rec = list.m_items[i];
				if (!rec)
					continue;
				const char* const name = anim_rec_name(rec);
				if (!name || !*name)
					continue;
				for (int k = 0; k < k_anim_pair_count; ++k) {
					anim_swap_t& s = g_anim_swap[k];
					if (!s.m_stock_rec && std::strcmp(name, k_anim_pairs[k].m_stock) == 0) {
						s.m_stock_rec = rec;
						++out.m_stock;
					}
					else if (!s.m_legacy_rec
						&& (std::strcmp(name, k_anim_pairs[k].m_legacy) == 0
							|| std::strcmp(name, k_anim_pairs[k].m_alt) == 0)) {
						s.m_legacy_rec = rec;
						++out.m_legacy;
					}
				}
			}
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			LOG_ERROR("[old_anims] exception while scanning resource list");
		}
	}

	int anim_swap_apply(bool want)
	{
		int applied = 0;
		__try {
			for (int i = 0; i < k_anim_pair_count; ++i) {
				anim_swap_t& s = g_anim_swap[i];
				if (!s.m_stock_rec || !s.m_legacy_rec)
					continue;
				void** const stock_slot = static_cast<void**>(s.m_stock_rec);
				void* const legacy_obj = *static_cast<void**>(s.m_legacy_rec);
				if (!legacy_obj)
					continue;
				s.m_legacy_obj = legacy_obj;
				if (want) {
					if (*stock_slot != legacy_obj) {
						if (s.m_writes >= 24) {
							if (s.m_writes == 24) {
								++s.m_writes;
								LOG_INFO("[old_anims] pair %d: record keeps being rewritten, stop", i);
							}
							continue;
						}
						s.m_stock_obj = *stock_slot;
						*stock_slot = legacy_obj;
						++s.m_writes;
					}
					++applied;
				}
				else if (s.m_stock_obj && *stock_slot == legacy_obj) {
					*stock_slot = s.m_stock_obj;
				}
			}
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			LOG_ERROR("[old_anims] exception while applying clip swap");
		}
		return applied;
	}

	void anim_reset_swaps()
	{
		g_anim_need_scan = true;
		g_anim_scan_rounds = 0;
		for (int i = 0; i < k_anim_pair_count; ++i) {
			g_anim_swap[i].m_stock_rec = nullptr;
			g_anim_swap[i].m_legacy_rec = nullptr;
			g_anim_swap[i].m_legacy_obj = nullptr;
			g_anim_swap[i].m_writes = 0;
		}
	}

} // namespace

void c_old_animations::init()
{
	const bool graph = redirect_viewmodel_graph();
	const bool mounted = mount_anim_dir();
	void* const fs = g_interfaces ? g_interfaces->m_file_system : nullptr;
	const int size = fs ? anim_file_size(fs, k_check_clip) : -1;
	LOG_INFO("[old_anims] init: graph=%d mount=%d clip=%d", static_cast<int>(graph), static_cast<int>(mounted), size);
}

bool c_old_animations::prepare()
{
	if (m_prepared)
		return true;

	const bool graph = redirect_viewmodel_graph();
	const bool mounted = mount_anim_dir();
	const bool loaded = load_manifest();
	LOG_INFO("[old_anims] prepare: graph=%d mount=%d manifest=%d", static_cast<int>(graph), static_cast<int>(mounted), static_cast<int>(loaded));
	if (graph && loaded) {
		m_prepared = true;
		m_fail_logged = false;
		return true;
	}
	return false;
}

void c_old_animations::scan()
{
	anim_scan_result_t res{};
	anim_scan(res);
	++g_anim_scan_rounds;
	LOG_INFO("[old_anims] scan %d: stock=%d legacy=%d", g_anim_scan_rounds, res.m_stock, res.m_legacy);
	if ((res.m_stock < k_anim_pair_count || res.m_legacy < k_anim_pair_count) && g_anim_scan_rounds < 24)
		g_anim_need_scan = true;
}

int c_old_animations::apply(bool want)
{
	return anim_swap_apply(want);
}

void c_old_animations::tick()
{
	if (!g_cfg)
		return;

	const bool want = g_cfg->old_animations.m_enabled;

	if (want != m_prev_want) {
		m_prev_want = want;
		if (want) {
			anim_reset_swaps();
			m_need_scan = true;
			m_state = state_off;
			if (m_prepared) {
				m_state = state_ready;
				g_anim_legacy_state = 1;
			}
		}
		else if (m_state == state_ready) {
			apply(false);
			if (m_logged_applied != 0) {
				m_logged_applied = 0;
				LOG_INFO("[old_anims] legacy clips off");
			}
		}
	}

	if (!want)
		return;

	static auto last_tick = std::chrono::steady_clock::now() - std::chrono::seconds(5);
	const auto now = std::chrono::steady_clock::now();
	if (now - last_tick < std::chrono::seconds(1))
		return;
	last_tick = now;

	if (m_state == state_off || m_state == state_failed) {
		if (m_prepared) {
			m_state = state_ready;
			m_fail_logged = false;
			g_anim_legacy_state = 1;
		}
		else if (prepare()) {
			m_state = state_ready;
			m_fail_logged = false;
			g_anim_legacy_state = 1;
		}
		else {
			m_state = state_failed;
			g_anim_legacy_state = 2;
			if (!m_fail_logged) {
				m_fail_logged = true;
				LOG_ERROR("[old_anims] failed to prepare legacy animation resources");
			}
			return;
		}
	}

	if (m_state != state_ready)
		return;

	if (g_anim_need_scan || m_need_scan) {
		g_anim_need_scan = false;
		m_need_scan = false;
		scan();
	}

	const int applied = apply(true);
	if (applied != m_logged_applied) {
		m_logged_applied = applied;
		LOG_INFO("[old_anims] legacy clips on %d/%d", applied, k_anim_pair_count);
	}
}

void c_old_animations::on_level_shutdown()
{
	if (m_state == state_ready)
		anim_reset_swaps();
}

