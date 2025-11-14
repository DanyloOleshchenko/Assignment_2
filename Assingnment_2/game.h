/**
 * @file game.h
 * @brief Two-player console game logic.
 */
#ifndef GAME_H
#define GAME_H

#include "deck.h"

typedef struct Game Game;
/** @brief Complete game state. */
struct Game {
    CardDeck hidden;
    CardDeck played;
    CardDeck hand[2];
    int current;
};

int  game_init(Game *g, int packs, unsigned seed);
void game_deal(Game *g, int cards_each);
void game_print_hands(const Game *g);

int  game_start_open_card(Game *g);
int  game_can_play_on(const Card *hand_card, const Card *top);
int  game_find_match_index(const CardDeck *hand, const Card *top, size_t *idx_out);
int  game_play_turn(Game *g);
int  game_replenish_hidden_if_needed(Game *g);
int  game_is_over(const Game *g, int *winner);

void game_free(Game *g);

#endif /* GAME_H */
