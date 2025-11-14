#include "deck.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int  deck_init(CardDeck *d) { /* TODO */ d->data=NULL; d->size=0; d->capacity=0; return 1; }
void deck_free(CardDeck *d) { /* TODO */ free(d->data); d->data=NULL; d->size=d->capacity=0; }

size_t deck_size(const CardDeck *d) { /* TODO */ return d ? d->size : 0; }
int  deck_is_empty(const CardDeck *d) { /* TODO */ return !d || d->size==0; }

int  deck_reserve(CardDeck *d, size_t cap) { /* TODO */ (void)d;(void)cap; return 0; }

int  deck_push_top(CardDeck *d, Card c) { /* TODO */ (void)d;(void)c; return 0; }
Card deck_pop_top(CardDeck *d, int *ok) { /* TODO */ if (ok) *ok=0; Card z={0,0}; return z; }

int  deck_insert_at(CardDeck *d, size_t idx, Card c) { /* TODO */ (void)d;(void)idx;(void)c; return 0; }
Card deck_remove_at(CardDeck *d, size_t idx, int *ok) { /* TODO */ if (ok) *ok=0; Card z={0,0}; return z; }

void deck_clear(CardDeck *d) { /* TODO */ (void)d; }

int  deck_fill_packs(CardDeck *d, int packs) { /* TODO */ (void)d;(void)packs; return 0; }

void deck_shuffle(CardDeck *ordered, CardDeck *shuffled, unsigned (*rng)(void))
{
    /* TODO: implement shuffle per spec */
    (void)ordered; (void)shuffled; (void)rng;
}

int  deck_transfer_top(CardDeck *src, CardDeck *dst) { /* TODO */ (void)src;(void)dst; return 0; }
int  deck_transfer_all_except_top(CardDeck *src, CardDeck *dst) { /* TODO */ (void)src;(void)dst; return 0; }

void deck_print_line(const CardDeck *d, char *buf, size_t buflen)
{
    /* TODO: stringify deck as a single line */
    (void)d;
    if (buflen) buf[0] = '\0';
}
