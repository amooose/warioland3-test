// Two players in the same game over the network, as the frontend runs it.
// What it does and how is in docs/COOP.md.
#ifndef COOP_H
#define COOP_H

#include "gb.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COOP_DEFAULT_PORT 27015

// Waits for the other player on this port, while the game goes on. False if
// the port can't be used.
bool coop_host(int port);
// Joins the game at "address" or "address:port", trying until it's there.
// False if that isn't an address.
bool coop_join(const char *address);
bool coop_active(void);
bool coop_connected(void); // the other player's there

// Between two frames of the game: tells the other player what happened in the
// last one, and does what happened in theirs
void coop_frame(GB *gb);
// Goes to where the other player is
void coop_go_to_partner(void);
// How it's going, for the window's title
const char *coop_status(void);
// The chat, with the other player wherever they are. It only opens while
// they're there.
void coop_chat_open(void);
bool coop_chat_typing(void);
void coop_chat_type(const char *utf8);
void coop_chat_erase(void); // the last character
void coop_chat_close(bool send);
void coop_say(const char *utf8); // at once
// Draws it in ARGB, to be put over the game; false if there's nothing to see
bool coop_chat_draw(uint32_t *pixels, int width, int height);
// For the tests: every frame waits for the other player's (or the one `lag`
// frames before, as over a slow network), and does what that tells and
// nothing later, so two games play the same way every time
void coop_play_in_step(int lag);
// Tells the other player, and ends it
void coop_stop(void);

#ifdef __cplusplus
}
#endif

#endif
