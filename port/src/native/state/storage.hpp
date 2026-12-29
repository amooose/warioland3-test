// What each part of the game's state is made of: plain bytes and words in the
// state's own storage. The layout is the original's RAM, so that the tests,
// the traces and the save states keep and compare it. A field is in its own
// WRAM bank. A name for more than a byte gives its first.
#pragma once

namespace wl3::state {

class Storage {
public:
	explicit Storage(GB *gb) : gb_(gb) {}

	// i bytes after start, in its page of $100 bytes (as the asm's inc l)
	uint8_t &in_page(uint8_t *start, int i) const
	{
		const auto at = static_cast<size_t>(start - gb_->wram[0]);
		return gb_->wram[0][(at & ~size_t{0xff}) | static_cast<uint8_t>(at + static_cast<size_t>(i))];
	}

	// where a byte of the state is in the original's address space, for what
	// keeps it as an address (the palette and HDMA configs)
	uint16_t address(const uint8_t *byte) const
	{
		for (int bank = 0; bank < 8; bank++) {
			ptrdiff_t at = byte - gb_->wram[bank];
			if (at >= 0 && at < 0x1000)
				return static_cast<uint16_t>((bank ? 0xd000 : 0xc000) + at);
		}
		return static_cast<uint16_t>(0xff80 + (byte - gb_->hram));
	}

	GB *gb() const { return gb_; }

protected:
	template <int BANK>
	uint8_t *bytes(int label) const { return &field<uint8_t, BANK>(static_cast<uint16_t>(label)); }
	template <class T, int BANK>
	T &field(uint16_t label) const
	{
		if constexpr (BANK == 0)
			return reinterpret_cast<T &>(gb_->wram[0][label - 0xc000]);
		else
			return reinterpret_cast<T &>(wram_storage(gb_, BANK)[label - 0xd000]);
	}
	template <class T>
	T &hram_field(uint16_t label) const { return reinterpret_cast<T &>(gb_->hram[label - 0xff80]); }

	GB *gb_;
};

} // namespace wl3::state
