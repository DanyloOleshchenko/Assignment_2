/**
 * @file sort.h
 * @brief Sorting for CardDeck.
 */
#ifndef SORT_H
#define SORT_H

#include "deck.h"

/** @brief Sort deck in-place using provided comparator. */
void deck_sort(CardDeck *d, int (*cmp)(const Card*, const Card*));

#endif /* SORT_H */
