/**
 * @file card.h
 * @brief Card ADT: suits, ranks, and helpers.
 * @date 2025-11-15
 * @author vidhisha nataraj 
 */

#ifndef CARD_H
#define CARD_H

#include <stddef.h>

/** @brief Card suit. */
enum Suit { SUIT_CLUBS = 0, SUIT_SPADES, SUIT_HEARTS, SUIT_DIAMONDS };

/** @brief Card rank from Two to Ace. */
enum Rank {
    RANK_TWO = 2, RANK_THREE, RANK_FOUR, RANK_FIVE, RANK_SIX, RANK_SEVEN,
    RANK_EIGHT, RANK_NINE, RANK_TEN, RANK_JACK, RANK_QUEEN, RANK_KING, RANK_ACE
};

/** @brief Single playing card (value + suit). */
typedef struct Card Card;
struct Card { enum Suit suit; enum Rank rank; };

/** @brief Construct a card value. 
* 
* @param suit Suit of the card.
* @param rank Rank of the card.
* @return A card struct with the given suit and rank.
*/
Card card_make(enum Suit suit, enum Rank rank);


/** @brief Compare two cards by rank then suit. 
* 
* @param a Pointer to first card.
* @param b Pointer to second card.
* @return -1 if a < b, 1 if a > b, 0 if they are identical.
*/
int  card_compare(const Card *a, const Card *b);

/** @brief Determines if two cards are exactly equal.
* 
* @param a Pointer to first card.
* @param b Pointer to second card.
* @return 1 if equal, 0 otheriwse.
*/
int  card_equal(const Card *a, const Card *b);

/** @brief Convert card to string like "Spade-Five".
* 
* @param c Pointer to card to convert.
* @param buf Output buffer where string will be written.
* @param buflen Size of the output buffer
* @return 1 on success, 0 if inputs are invalid or buffer is too small.
*/
int card_to_string(const Card *c, char *buf, size_t buflen);

#endif /* CARD_H */
