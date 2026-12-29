// The treasure collection (bank26.asm): pages of treasures, the ones found
// in their colours, a cursor, and links between treasures that go together.
// See overworld.hpp.
#include "../home/ow.hpp"
#include "../engine/font_counts.hpp"
#include "treasure_collection.hpp"
#include "overworld.hpp"
#include "../home/system.hpp"
#include "../home/vblank_routines.hpp"
#include "../data/overworld/treasure_collection.hpp"

namespace wl3::overworld {

namespace {

constexpr uint8_t COLLECTION_BANK = 0x26; // the scene objects' framesets and OAM data
// the cells' positions (tables in the routines' own code)
// the low bytes of the cells' places in wTilemap
constexpr uint8_t NO_LINK = 0x80;

static_assert(wCollectionCol == wCollectionRow + 1);

} // namespace

TreasureCollection::TreasureCollection(GB *gb) : MapPart(gb, rom::TREASURE_COLLECTION_BANK) {}

void TreasureCollection::init()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	play_music2(gb_, MUSIC_TREASURE_COLLECTION);
	display_.scroll_to(0, 0);
	VBLANK_COLLECTION.install(gb_);
	home::fill(gb_, &collection_.row(), 0, 0x800);
	home::fill(gb_, &object(0).y(), 0, 0x200);
	vblank_.hdma() = 0;

	// the first time, the page and cell of the treasure just found
	if (!collection_.is_collection_open()) {
		uint8_t page = 0, cell = 0;
		uint8_t treasure = game_.transition_param();
		if (treasure && treasure < NUM_TREASURES) {
			while (treasure >= NUM_COLLECTION_CELLS + 1) {
				++page;
				treasure = static_cast<uint8_t>(treasure - NUM_COLLECTION_CELLS);
			}
			cell = static_cast<uint8_t>(treasure - 1);
		}
		collection_.page() = page;
		collection_.cell() = cell;
		collection_.is_collection_open() = TRUE;
	}
	set_row_and_column(collection_.row(), collection_.col(), collection_.cell());
	move_cursor();

	routines_.load_bg_pals(pals::INIT.at(gb_));
	routines_.load_ob_pals(pals::INIT_2.at(gb_));
	decompress(rom::TREASURE_COLLECTION_CURSOR_GFX.bank, rom::TREASURE_COLLECTION_CURSOR_GFX.addr, v0Tiles0);
	decompress(rom::TREASURE_COLLECTION_GFX.bank, rom::TREASURE_COLLECTION_GFX.addr, v0Tiles2);
	load_page_gfx();
	display_.use_vram(1);
	routines_.copy_bc(rom::NUMBERS_GFX.at(gb_), v1Tiles1 + 0x20 * TILE_SIZE, 0x14 * TILE_SIZE);
	display_.use_vram(0);
	decompress(rom::TREASURE_COLLECTION_ATTRMAP.bank, rom::TREASURE_COLLECTION_ATTRMAP.addr, map_.attributes());
	decompress(rom::TREASURE_COLLECTION_TILEMAP.bank, rom::TREASURE_COLLECTION_TILEMAP.addr, map_.tiles());
	apply_page_pals();
	// the page number
	for (int i = 0; i < 3; i++) {
		*map_.attributes(1, 2 + i) = 0x1 | BG_BANK1;
		*map_.attributes(2, 2 + i) = 0x1 | BG_BANK1;
	}
	*map_.tiles(1, 16) = static_cast<uint8_t>(collection_.page() + 1 + 0x20);
	routines_.copy_bc(map_.tiles(), v0BGMap1, 18 * TILEMAP_WIDTH);
	display_.use_vram(1);
	routines_.copy_bc(map_.attributes(), v0BGMap1, 18 * TILEMAP_WIDTH);
	display_.use_vram(0);
		engine::print_num_collected_treasures(gb_, v0BGMap1 + 1 * TILEMAP_WIDTH + 2);

	set_state(object(1), 0x01); // the cursor
	// the page arrows
	object(9).x() = 0x08;
	object(9).y() = 0x10;
	object(10).x() = 0x98;
	object(10).y() = 0x10;
	display_.show(LCDC_ON | LCDC_BG_9C00 | LCDC_OBJ_16 | LCDC_OBJ_ON | LCDC_BG_ON);
	++game_.sub_state();
}

// the page's treasures, and the 101st's
void TreasureCollection::load_page_gfx()
{
	constexpr uint16_t PAGE_SIZE = NUM_TREASURE_TILES * NUM_COLLECTION_CELLS * TILE_SIZE;
	uint16_t gfx = static_cast<uint16_t>(rom::TREASURE_GFX.addr + 4 * TILE_SIZE + collection_.page() * PAGE_SIZE);
	routines_.copy_bc(gfx, v0Tiles1 + 0x20 * TILE_SIZE, PAGE_SIZE);
	routines_.copy(rom::TREASURE101_GFX.at(gb_), v0Tiles1 + 0x7c * TILE_SIZE, NUM_TREASURE_TILES * TILE_SIZE);
}

// The page's treasures: the ones found in their palettes, the others
// hidden.
void TreasureCollection::apply_page_pals()
{
	uint8_t &cell = collection_.pal_cell();
	uint8_t &treasure = collection_.pal_treasure();
	cell = 0;
	treasure = static_cast<uint8_t>(collection_.page() * NUM_COLLECTION_CELLS + 1);
	do {
		// the cell's top-left tile
		uint8_t *top = map_.tiles() + (cell >= NUM_COLLECTION_COLS ? 0x100 : 0) + mem_[static_cast<uint16_t>(CELL_MAP_LOW + cell)];
		uint8_t *bottom = top + TILEMAP_WIDTH;
		if (!routines_treasure_collected(treasure)) {
			top[0] = 0xfc;
			top[1] = 0xfe;
			bottom[0] = 0xfd;
			bottom[1] = 0xff;
			for (uint8_t *tile : {top, top + 1, bottom, bottom + 1})
				map_.attribute_of(tile) = 0x04;
		} else {
			uint8_t pal = rom::TREASURE_OB_PALS.at(gb_)[treasure];
			for (uint8_t *tile : {top, top + 1, bottom, bottom + 1})
				map_.attribute_of(tile) = pal;
		}
		++cell;
		++treasure;
	} while (cell != NUM_COLLECTION_CELLS);
}

bool TreasureCollection::routines_treasure_collected(uint8_t treasure)
{
	return home::is_treasure_collected(gb_, treasure);
}

// a cell's row and column, at dest and dest + 1 (stepping in its page)
void TreasureCollection::set_row_and_column(uint8_t &to_row, uint8_t &to_column, uint8_t cell)
{
	uint8_t row = 0;
	while (cell >= NUM_COLLECTION_COLS) {
		cell = static_cast<uint8_t>(cell - NUM_COLLECTION_COLS);
		++row;
	}
	to_row = row;
	to_column = cell;
}

// GetCollectionCellCoords: the cursor (scene object 1) on the cell
void TreasureCollection::move_cursor()
{
	object(1).y() = mem_[static_cast<uint16_t>(CELL_Y + collection_.row())];
	object(1).x() = mem_[static_cast<uint16_t>(CELL_X + collection_.col())];
}

void TreasureCollection::update()
{
	home::process_dpad_repeat(gb_);
	handle_input();
	animate();
	routines_.clear_unused_virtual_oam();
}

// B closes; A held with left or right turns the page; the d-pad moves
// the cursor, across pages at the sides.
void TreasureCollection::handle_input()
{
	if (has_bit(input_.pressed(), B_PAD_B)) {
		stop_music2(gb_);
		sound_.sfx().hi() = 0xff; // stop_sfx
		sound_.sfx().lo() = 0x00;
		game_.sub_state() = 0x08;
		return;
	}
	uint8_t &page = collection_.page();
	uint8_t &held = input_.down();
	if (has_bit(held, B_PAD_A)) {
		if (!collection_.scroll_mode()) {
			collection_.scroll_mode() = TRUE;
			set_state(object(9), 0x03);
			set_state(object(10), 0x04);
		}
		if (has_bit(held, B_PAD_RIGHT))
			page = page == 0x04 ? 0 : static_cast<uint8_t>(page + 1);
		else if (has_bit(held, B_PAD_LEFT))
			page = page ? static_cast<uint8_t>(page - 1) : 0x04;
		else
			return;
		play_sfx(gb_, SFX_0EB);
		stop_music2(gb_);
		game_.sub_state() = 0x0c;
		return;
	}

	collection_.scroll_mode() = 0;
	object(9).state() = 0;
	object(10).state() = 0;
	uint8_t &pressed = input_.pressed();
	uint8_t &col = collection_.col();
	uint8_t &row = collection_.row();
	uint8_t cell;
	if (has_bit(pressed, B_PAD_RIGHT)) {
		if (col == NUM_COLLECTION_COLS - 1) { // the next page
			col = 0;
			collection_.cell() = static_cast<uint8_t>(collection_.cell() - NUM_COLLECTION_ROWS);
			if (++page == NUM_COLLECTION_PAGES)
				page = 0;
			change_page();
			return;
		}
		++col;
		cell = static_cast<uint8_t>(collection_.cell() + 1);
	} else if (has_bit(pressed, B_PAD_LEFT)) {
		if (!col) { // the page before
			col = NUM_COLLECTION_ROWS;
			collection_.cell() = static_cast<uint8_t>(collection_.cell() + NUM_COLLECTION_ROWS);
			if (--page == 0xff)
				page = NUM_COLLECTION_PAGES - 1;
			change_page();
			return;
		}
		--col;
		cell = static_cast<uint8_t>(collection_.cell() - 1);
	} else {
		bool up = has_bit(pressed, B_PAD_UP);
		if (!up && !has_bit(pressed, B_PAD_DOWN)) {
			process_link_state();
			return;
		}
		if (up ? !row : row >= NUM_COLLECTION_ROWS - 1) {
			play_sfx(gb_, SFX_0E5); // can't scroll
			return;
		}
		if (up) {
			--row;
			cell = static_cast<uint8_t>(collection_.cell() - NUM_COLLECTION_COLS);
		} else {
			++row;
			cell = static_cast<uint8_t>(collection_.cell() + NUM_COLLECTION_COLS);
		}
	}
	collection_.cell() = cell;
	play_sfx(gb_, SFX_0E2);
	for (int n = 2; n <= 8; n++)
		object(n).state() = 0;
	collection_.link_state() = 0;
	collection_.link_state_counter() = 0;
	move_cursor();
}

void TreasureCollection::change_page()
{
	play_sfx(gb_, SFX_0EB);
	game_.sub_state() = 0x0c;
}

// The treasures linked to the current one get a marker, after a delay.
void TreasureCollection::process_link_state()
{
	++collection_.link_state_counter();
	switch (collection_.link_state()) {
	case 0:
		advance_link_state();
		break;
	case 1: // wait
		if (collection_.link_state_counter() >= 0x14)
			advance_link_state();
		break;
	case 2: { // the linked cells
		uint16_t page = rom::COLLECTION_LINK_TABLE.at(gb_).word(collection_.page() * 2);
		uint16_t links = mem_.word(static_cast<uint16_t>(page + collection_.cell() * 2));
		if (mem_[links] == NO_LINK) {
			advance_link_state();
			break;
		}
		routines_.copy(links, &collection_.linked_cells(), 7);
		advance_link_state();
		advance_link_state();
		break;
	}
	case 4:
		place_link_markers();
		break;
	case 3:
	case 5:
		break;
	default: // past the table
		impossible(gb_);
		break;
	}
}

void TreasureCollection::advance_link_state()
{
	collection_.link_state_counter() = 0;
	++collection_.link_state();
}

// scene objects 2 to 8 on the linked cells, other than the cursor's
void TreasureCollection::place_link_markers()
{
	for (int i = 0; i < 7; i++) {
		uint8_t linked = (&collection_.linked_cells())[i];
		if (linked == NO_LINK)
			break;
		uint8_t cell = static_cast<uint8_t>(linked - 1);
		if (cell == collection_.cell())
			continue;
		const SceneObject marker = object(2 + i);
		set_row_and_column(marker.y(), marker.x(), cell);
		set_state(marker, 0x02);
		// row and column to y and x
		marker.y() = mem_[static_cast<uint16_t>(LINK_ROW_Y + marker.y())];
		marker.x() = mem_[static_cast<uint16_t>(LINK_COL_X + marker.x())];
	}
	advance_link_state();
}

// The scene objects: the cursor, the link markers, the page arrows.
void TreasureCollection::animate()
{
	static constexpr uint16_t FRAMESETS[4] = {
		ADDR_Frameset_9ace1, ADDR_Frameset_9acea, ADDR_Frameset_9acf3, ADDR_Frameset_9acfc,
	};
	for (int n = 1; n <= 10; n++) {
		const SceneObject obj = object(n);
		uint8_t s = obj.state();
		if (!s)
			continue;
		if (s > 4) {
			impossible(gb_);
			continue;
		}
		// Func_9a9ec, then Func_9aa59
		home::update_ow_animation(gb_, COLLECTION_BANK, obj, FRAMESETS[s - 1]);
		home::load_ow_sprite_with_scroll(gb_, COLLECTION_BANK, sprites::ANIMATE, obj.oam());
	}
}

} // namespace wl3::overworld
