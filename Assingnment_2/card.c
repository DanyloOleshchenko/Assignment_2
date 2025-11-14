#include "card.h"
#include <stdio.h>

Card
card_make(enum Suit suit, enum Rank rank)
{
    /* TODO: implement properly */
    Card c; c.suit = suit; c.rank = rank; return c;
}

int
card_compare(const Card *a, const Card *b)
{
    /* TODO: implement proper comparison */
    (void)a; (void)b;
    return 0;
}

int
card_equal(const Card *a, const Card *b)
{
    /* TODO: implement equality */
    (void)a; (void)b;
    return 0;
}

void
card_to_string(const Card *c, char *buf, size_t buflen)
{
    /* TODO: implement string formatting */
    (void)c;
    if (buflen) buf[0] = '\0';
}
