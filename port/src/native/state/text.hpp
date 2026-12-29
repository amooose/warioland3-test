// Text being printed.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Text : public Storage {
public:
	using Storage::Storage;

	uint8_t &delay_counter() const { return field<uint8_t, 2>(wTextDelayCounter); }
	uint8_t &print_info() const { return field<uint8_t, 2>(wTextPrintInfo); }
	uint8_t &line() const { return field<uint8_t, 2>(wCurTextLine); }
	uint8_t &buffer_line() const { return field<uint8_t, 2>(wCurTextBufferLine); }
	uint8_t &line_pos() const { return field<uint8_t, 2>(wCurTextLinePos); }
	uint8_t &buffer_page() const { return field<uint8_t, 2>(wCurTextBufferPage); }
	uint8_t &bg_map_to_print_text() const { return field<uint8_t, 2>(wBGMapToPrintText); }
	Little16 &pending_char_dest() const { return field<Little16, 2>(wPendingCharDest); }
	uint8_t &pending_char_tile() const { return field<uint8_t, 2>(wPendingCharTile); }
	uint8_t &pending_char_attr() const { return field<uint8_t, 2>(wPendingCharAttr); }
	uint8_t &tile_buffer() const { return field<uint8_t, 2>(wTileBuffer); }
	uint8_t &best_time_tiles() const { return field<uint8_t, 2>(w2df00); }
	uint8_t &printed_level() const { return field<uint8_t, 2>(w2dfff); }
	// the scenes' text: all of it, the 4 lines of the text box, blank ones
	uint8_t *scene_text(int line = 0) const { return bytes<BANK_wTextBuffer>(wTextBuffer + line * TEXT_LINE_LENGTH); }
	uint8_t *box(int line = 0) const { return bytes<BANK_wText>(wText + line * TEXT_LINE_LENGTH); }
	uint8_t *blank_text() const { return bytes<BANK_wClearedTextBuffer>(wClearedTextBuffer); }
};

} // namespace wl3::state
