/**
 * @file deck.c
 * @brief Defining CardDeck operations
 * @date 2025-11-16
 * @author vidhisha nataraj
 */
#include "deck.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int  deck_init(CardDeck *d) 
{ 
    if (!d) return 0;
    d->data = NULL;
    d->size = 0;
    d->capacity = 0;
    return 1;
    
}

void deck_free(CardDeck *d) 
{
    if (!d) return;
    free(d->data); 
    d->data = NULL; 
    d->size = d->capacity = 0;
}

size_t deck_size(const CardDeck *d) 
{ 
    return d ? d->size : 0; 
}

int  deck_is_empty(const CardDeck *d) 
{ 
    return !d || d->size==0; 
}

int  deck_reserve(CardDeck *d, size_t cap) 
{ 
    if (!d) return 0; // to make sure it is not NULL

    if (cap <= d->capacity)
        return 1; // enough space already 

    // reallocate memory to the new size
    Card* newdata = realloc(d->data, cap * sizeof(Card));
    if (!newdata)
        return 0; // allocation failed

    d->data = newdata;
    d->capacity = cap;
    return 1;
}

int  deck_push_top(CardDeck *d, Card c) 
{ 
    if (!d) return 0;

    if (d->size == d->capacity)
        if (!deck_reserve(d, d->size + 1))
            return 0;

    d->data[d->size] = c;
    d->size++;
    return 1;
}

Card deck_pop_top(CardDeck* d, int* ok)
{
    if (deck_is_empty(d)) {
        if (ok) *ok = 0;
        Card temp = { 0,0 };
        return temp;
    }

    Card c = d->data[d->size - 1]; // top card is last element
    d->size--;

    if (ok) *ok = 1;
    return c;
}

int  deck_insert_at(CardDeck *d, size_t idx, Card c) 
{ 
    if (!d) return 0;
    if (idx > d->size) return 0; // out of bounds

    // check for space for one more card
    if (!deck_reserve(d, d->size + 1))
        return 0;

    // shift elements to the right to make space
    for (size_t i = d->size; i > idx; i--) {
        d->data[i] = d->data[i - 1];
    }

    //place new card
    d->data[idx] = c;
    d->size++;

    return 1;
}
Card deck_remove_at(CardDeck *d, size_t idx, int *ok) 
{ 
    Card empty = { 0,0 };

    if (!d || idx >= d->size) {
        if (ok) *ok = 0;
        return empty;
    }

    Card removed = d->data[idx];

    // shift cards after idx to left
    for (size_t i = idx; i < d->size - 1; i++) {
        d->data[i] = d->data[i + 1];
    }

    // decrease size of the deck
    d->size--;

    if (ok) *ok=0; 
    return removed;
}

void deck_clear(CardDeck *d) 
{
    if (!d) return;
    d->size = 0;
}

int  deck_fill_packs(CardDeck *d, int packs) 
{ 
    if (!d || packs <= 0) return 0;

    if (!deck_reserve(d, d->size + packs * 52))
        return 0;

    for (int p = 0; p < packs; p++) {
        for (int s = 0; s < 4; s++) { // four suits
            for (int r = 0; r < 13; r++) { // 13 types
                Card c = card_make((enum Suit)s, (enum Rank)r);
                deck_push_top(d, c);
            }
        }
    }

    return 1;
}

void deck_shuffle(CardDeck *ordered, CardDeck *shuffled, unsigned (*rng)(void))
{
    if (!ordered || !shuffled || !rng) return;
    
    deck_clear(shuffled);

    while (!deck_is_empty(ordered)) {
        unsigned r = rng() % ordered->size;
        int ok;
        Card c = deck_remove_at(ordered, r, &ok);
        if (!ok) return;
        deck_push_top(shuffled, c);
    }
}

int  deck_transfer_top(CardDeck *src, CardDeck *dst) 
{  
    if (!src || !dst) return 0;

    int ok;
    Card c = deck_pop_top(src, &ok);
    if (!ok) return 0;

    return deck_push_top(dst, c);
}
int  deck_transfer_all_except_top(CardDeck *src, CardDeck *dst) 
{ 
    if (!src || !dst) return 0;

    while (src->size > 1) {
        if (!deck_transder_top(src, dst))
            return 0;
    }

    return 1;
}

void deck_print_line(const CardDeck *d, char *buf, size_t buflen)
{
    if (!d || !buf || !buflen == 0) {
        if (buf) buf[0] = '\0';
        return;
    }

    buf[0] = '\0';

    for (size_t i = 0; i < d->size; i++) {
        char tmp[32];
        card_to_string(&d->data[i], tmp, sizeof(tmp));

        if (strlen(buf) + strlen(tmp) + 2 < buflen) {
            strcat(buf, tmp);
            if (i < d->size - 1)
                strcat(buf, " ");
        } else {
            break; // prevent buffer overflow
        }
    }
}
