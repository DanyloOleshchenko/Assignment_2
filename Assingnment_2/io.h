/**
 * @file io.h
 * @brief Console I/O helpers.
 */
#ifndef IO_H
#define IO_H

#include "deck.h"

int  io_read_int(const char *prompt, int min, int max, int *out_value);
void io_print_player_hand(int player_idx, const CardDeck *hand);
void io_print_move(const char *msg);
void io_print_card(const char *prefix, const Card *c);

#endif /* IO_H */
