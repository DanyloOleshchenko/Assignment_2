/**
 * @file card.h
 * @brief Card ADT: suits, ranks, and helpers.
 * @date 2025-11-13
 */
#ifndef CARD_H
#define CARD_H

#include <stddef.h>

/** @brief Card suit. */
enum Suit { SUIT_CLUB, SUIT_SPADE, SUIT_HEART, SUIT_DIAMOND };

/** @brief Card rank from Two to Ace. */
enum Rank {
    RANK_TWO, RANK_THREE, RANK_FOUR, RANK_FIVE, RANK_SIX, RANK_SEVEN,
    RANK_EIGHT, RANK_NINE, RANK_TEN, RANK_JACK, RANK_QUEEN, RANK_KING, RANK_ACE
};

/** @brief Single playing card (value + suit). */
typedef struct Card Card;
struct Card { enum Suit suit; enum Rank rank; };

/** @brief Construct a card value. */
Card card_make(enum Suit suit, enum Rank rank);

/** @brief Compare two cards by rank then suit. @return -1/0/1 */
int  card_compare(const Card *a, const Card *b);

/** @brief Strict equality. */
int  card_equal(const Card *a, const Card *b);

/** @brief Convert card to string like "Spade-Five". */
void card_to_string(const Card *c, char *buf, size_t buflen);

#endif /* CARD_H */
