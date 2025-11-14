#include "game.h"
#include "sort.h"
#include "rng.h"
#include "io.h"
#include <stdio.h>

int  game_init(Game *g, int packs, unsigned seed) { /* TODO */ (void)g;(void)packs;(void)seed; return 0; }
void game_deal(Game *g, int cards_each) { /* TODO */ (void)g;(void)cards_each; }
void game_print_hands(const Game *g) { /* TODO */ (void)g; }

int  game_start_open_card(Game *g) { /* TODO */ (void)g; return 0; }
int  game_can_play_on(const Card *hand_card, const Card *top) { /* TODO */ (void)hand_card;(void)top; return 0; }
int  game_find_match_index(const CardDeck *hand, const Card *top, size_t *idx_out) { /* TODO */ (void)hand;(void)top;(void)idx_out; return 0; }
int  game_play_turn(Game *g) { /* TODO */ (void)g; return 0; }
int  game_replenish_hidden_if_needed(Game *g) { /* TODO */ (void)g; return 0; }
int  game_is_over(const Game *g, int *winner) { /* TODO */ (void)g;(void)winner; return 0; }

void game_free(Game *g) { /* TODO */ (void)g; }
