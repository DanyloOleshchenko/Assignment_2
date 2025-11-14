#include "io.h"
#include <stdio.h>

int
io_read_int(const char *prompt, int min, int max, int *out_value)
{
    /* TODO: input reading and validation */
    (void)prompt; (void)min; (void)max;
    if (out_value) *out_value = 0;
    return 0;
}

void io_print_player_hand(int player_idx, const CardDeck *hand)
{
    /* TODO: pretty-print hand */
    (void)player_idx; (void)hand;
}

void io_print_move(const char *msg)
{
    /* TODO: message output */
    (void)msg;
}

void io_print_card(const char *prefix, const Card *c)
{
    /* TODO: single card print */
    (void)prefix; (void)c;
}
