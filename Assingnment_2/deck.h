/**
 * @file deck.h
 * @brief CardDeck ADT: dynamic array-based deck operations.
 */
#ifndef DECK_H
#define DECK_H

#include <stddef.h>
#include "card.h"

typedef struct CardDeck CardDeck;
/** @brief A resizable array of cards. */
struct CardDeck { Card *data; size_t size; size_t capacity; };

/** @brief Initialize an empty deck. */
int  deck_init(CardDeck *d);
/** @brief Free memory used by a deck. */
void deck_free(CardDeck *d);

/** @brief Current number of cards. */
size_t deck_size(const CardDeck *d);
/** @brief Whether deck is empty. */
int  deck_is_empty(const CardDeck *d);

/** @brief Ensure capacity. */
int  deck_reserve(CardDeck *d, size_t cap);

/** @brief Push to top (end). */
int  deck_push_top(CardDeck *d, Card c);
/** @brief Pop from top (end). */
Card deck_pop_top(CardDeck *d, int *ok);

/** @brief Insert at index. */
int  deck_insert_at(CardDeck *d, size_t idx, Card c);
/** @brief Remove from index. */
Card deck_remove_at(CardDeck *d, size_t idx, int *ok);

/** @brief Clear without freeing capacity. */
void deck_clear(CardDeck *d);

/** @brief Fill with M packs (M*52 cards). */
int  deck_fill_packs(CardDeck *d, int packs);

/** @brief Shuffle using "pull r-th from ordered to front of shuffled". */
void deck_shuffle(CardDeck *ordered, CardDeck *shuffled, unsigned (*rng)(void));

/** @brief Move top card between decks. */
int  deck_transfer_top(CardDeck *src, CardDeck *dst);
/** @brief Move all except the top card. */
int  deck_transfer_all_except_top(CardDeck *src, CardDeck *dst);

/** @brief Render deck to one console line. */
void deck_print_line(const CardDeck *d, char *buf, size_t buflen);

#endif /* DECK_H */
