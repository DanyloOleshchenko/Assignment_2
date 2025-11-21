/**
 * @file card.c
 * @brief Defining simple Card operations
 * @date 2025-11-16
 * @author vidhisha nataraj
 */

#include "card.h"
#include <stdio.h>
#include <string.h>

Card
card_make(enum Suit suit, enum Rank rank)
{
    Card c; 
    c.suit = suit; 
    c.rank = rank; 
    return c;
}

int
card_compare(const Card *a, const Card *b)
{
    // compare ranks first
    if (a->rank < b->rank)
        return -1;
    if (a->rank > b->rank)
        return 1;

    // if ranks are equal then compare suits
    if (a->suit < b->suit)
        return -1;
    if (a->suit > b->suit)
        return 1;

    // if completely equal
    return 0;
}

int
card_equal(const Card *a, const Card *b)
{
    // both suit and rank must be equal
    return (a->rank == b->rank && a->suit == b->suit);
}

int
card_to_string(const Card *c, char *buf, size_t buflen)
{
    const char* suit_names[] = {
        "Clubs", "Spades", "Hearts", "Diamonds"
    };

    const char* rank_names[] = {
        NULL, NULL, // index 0,1 are unused
        "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Jack", "Queen", "King",
        "Ace"
    };

    if (!c || !buf || buflen == 0)
        return 0;

    // writes string into buffer without overflowing
    int written = snprintf(
        buf, buflen, "%s-%s",
        suit_names[c->suit], rank_names[c->rank] // convert to text
    );

    return (written > 0 && (size_t)written < buflen);
}
