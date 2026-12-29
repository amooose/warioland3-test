#include "world.hpp"
#include "messages.hpp"

#include <algorithm>

namespace wl3::coop {

namespace {

constexpr int DRAW_FRAMES = 4; // what the game had queued to draw may come after
constexpr int MAX_COINS = 999;
constexpr int BLOCKS_A_MESSAGE = 0x4000;

} // namespace

// ---- The level ----

void World::enter_level(GB *gb)
{
	const LevelMap map(gb);
	for (int at = 0; at < LevelMap::SIZE; at++)
		known_[at] = map[at];
	to_apply_.clear();
	to_draw_.clear();
}

void World::collect_blocks(GB *gb, uint8_t level, Connection &to)
{
	const LevelMap map(gb);
	Writer changes(BLOCKS);
	changes.u8(level);
	int count = 0;
	for (int at = 0; at < LevelMap::SIZE && count < BLOCKS_A_MESSAGE; at++) {
		if (!((map[at] ^ known_[at]) & LevelMap::shared(at)))
			continue;
		known_[at] = map[at];
		changes.u16(at).u8(map[at] & LevelMap::shared(at));
		count++;
	}
	if (count)
		to.send(changes);
}

void World::take_blocks(Reader &message, uint8_t level)
{
	if (message.u8() != level)
		return;
	for (;;) {
		const int at = message.u16();
		const uint8_t block = message.u8();
		if (!message.ok())
			return;
		if (at < LevelMap::SIZE)
			to_apply_[at] = block;
	}
}

void World::write_map(GB *gb, Writer &message) const
{
	const LevelMap map(gb);
	for (int at = 0; at < LevelMap::SIZE; at++)
		message.u8(map[at]);
}

// (with the objects that have spawned there: those are the other player's,
// or gone)
void World::read_map(GB *gb, Reader &message)
{
	const LevelMap map(gb);
	for (int at = 0; at < LevelMap::SIZE; at++) {
		const uint8_t block = message.u8();
		if (!message.ok())
			return;
		if ((map[at] ^ block) & LevelMap::shared(at))
			to_draw_[at] = DRAW_FRAMES;
		map[at] = known_[at] = block;
	}
}

void World::apply_blocks(GB *gb)
{
	const LevelMap map(gb);
	for (const auto &[at, block] : to_apply_) {
		const uint8_t shared = LevelMap::shared(at);
		map[at] = static_cast<uint8_t>((map[at] & ~shared) | (block & shared));
		known_[at] = map[at];
		to_draw_[at] = DRAW_FRAMES;
	}
	to_apply_.clear();
	for (auto it = to_draw_.begin(); it != to_draw_.end();) {
		draw_block(gb, it->first);
		it = --it->second ? std::next(it) : to_draw_.erase(it);
	}
}

// Its four tiles, if it's where the background is up to date: around the
// screen. (The rest is drawn as it scrolls in.)
void World::draw_block(GB *gb, int at) const
{
	const int row = at >> 8, column = at & 0xff;
	const state::Camera camera(gb);
	const int x = column * 16 - camera.scx(), y = row * 16 - camera.scy();
	if (column >= LEVEL_WIDTH || x <= -24 || x >= SCREEN_WIDTH_PX + 16 || y <= -24 || y >= SCREEN_HEIGHT_PX + 16)
		return;
	const state::Room room(gb);
	const int block = (LevelMap(gb)[at] & 0x7f) * 4;
	for (int tile = 0; tile < 4; tile++) {
		const int place = v0BGMap0 - 0x8000 + ((row * 2 + tile / 2) & 31) * TILEMAP_WIDTH + ((column * 2 + tile % 2) & 31);
		gb->vram[0][place] = (&room.block_tiles())[block + tile];
		gb->vram[1][place] = (&room.block_attributes())[block + tile];
	}
}

// ---- What's kept ----

void World::Progress::add(const Progress &other)
{
	for (int i = 0; i < TREASURE_BYTES; i++)
		treasures[i] |= other.treasures[i];
	for (int i = 0; i < COIN_FLAG_BYTES; i++)
		coin_flags[i] |= other.coin_flags[i];
	power_up = std::max(power_up, other.power_up);
	modes |= other.modes;
}

World::Progress World::progress_of(GB *gb)
{
	const state::Progress progress(gb);
	Progress now;
	for (int i = 0; i < TREASURE_BYTES; i++)
		now.treasures[i] = progress.treasures_collected(i);
	for (int i = 0; i < COIN_FLAG_BYTES; i++)
		now.coin_flags[i] = progress.musical_coin_flags(i);
	now.power_up = std::min<uint8_t>(progress.power_up_level() & POWER_UP_MASK, SUPER_GRAB_GLOVES);
	// (whether they play time attack is each player's own)
	now.modes = progress.game_mode_flags() & ((1 << MODE_GAME_CLEARED_F) | (1 << MODE_FOUGHT_A_HIDDEN_FIGURE_F));
	return now;
}

// In BCD in the game
int World::coins_of(GB *gb)
{
	const uint16_t bcd = state::Progress(gb).num_coins();
	return (bcd >> 8 & 0x0f) * 100 + (bcd >> 4 & 0x0f) * 10 + (bcd & 0x0f);
}

void World::set_coins(GB *gb, int coins)
{
	state::Progress(gb).num_coins() = static_cast<uint16_t>(coins / 100 << 8 | coins / 10 % 10 << 4 | coins % 10);
}

void World::enter_game(GB *gb)
{
	if (coins_ >= 0)
		set_coins(gb, coins_);
	else
		coins_ = coins_of(gb);
}

void World::collect_progress(GB *gb, Connection &to, bool all)
{
	const int coins = coins_of(gb);
	if (coins != coins_)
		to.send(Writer(COINS).u16(static_cast<unsigned>(coins - coins_)));
	coins_ = coins;

	Progress now = progress_of(gb);
	now.add(shared_);
	if (now == shared_ && !all)
		return;
	shared_ = now;
	Writer message(PROGRESS);
	message.raw(now.treasures.data(), TREASURE_BYTES).raw(now.coin_flags.data(), COIN_FLAG_BYTES).u8(now.power_up).u8(now.modes);
	to.send(message);
}

void World::take_coins(GB *gb, int change, bool in_game)
{
	if (coins_ < 0)
		return;
	coins_ = std::clamp(coins_ + change, 0, MAX_COINS);
	if (in_game)
		set_coins(gb, coins_);
}

void World::take_progress(Reader &message)
{
	Progress theirs;
	message.raw(theirs.treasures.data(), TREASURE_BYTES);
	message.raw(theirs.coin_flags.data(), COIN_FLAG_BYTES);
	theirs.power_up = std::min<uint8_t>(message.u8(), SUPER_GRAB_GLOVES);
	theirs.modes = message.u8();
	theirs.treasures[TREASURE_BYTES - 1] &= static_cast<uint8_t>((1 << (NUM_TREASURES % 8)) - 1);
	if (message.ok())
		shared_.add(theirs);
}

int World::apply_progress(GB *gb)
{
	const Progress now = progress_of(gb);
	Progress all = now;
	all.add(shared_);
	if (all == now)
		return 0;
	const state::Progress progress(gb);
	int found = 0, count = 0;
	for (int treasure = 1; treasure < NUM_TREASURES; treasure++) {
		const bool have = all.treasures[treasure / 8] >> (treasure % 8) & 1;
		count += have;
		if (have && !(now.treasures[treasure / 8] >> (treasure % 8) & 1))
			found = treasure;
	}
	for (int i = 0; i < TREASURE_BYTES; i++)
		progress.treasures_collected(i) = all.treasures[i];
	for (int i = 0; i < COIN_FLAG_BYTES; i++)
		progress.musical_coin_flags(i) = all.coin_flags[i];
	progress.num_collected_treasures() = static_cast<uint16_t>(count / 100 << 8 | count / 10 % 10 << 4 | count % 10);
	// (its other bits are what the Action Help is open for)
	progress.power_up_level() = static_cast<uint8_t>((progress.power_up_level() & ~POWER_UP_MASK) | all.power_up);
	progress.game_mode_flags() |= all.modes;
	return found;
}

} // namespace wl3::coop
