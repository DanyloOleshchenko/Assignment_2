/**
 * @file deck.h
 * @brief CardDeck ADT: dynamic array-based deck operations.
 * @date 2025-11-16
 * @author vidhisha nataraj
 */
#ifndef DECK_H
#define DECK_H

#include <stddef.h>
#include "card.h"

typedef struct CardDeck CardDeck;
/** @brief A resizable array of cards. */
struct CardDeck { Card *data; size_t size; size_t capacity; };

/** @brief Initialize an empty deck. 
* 
* @param d Pointer to deck to initialize.
* @return 1 on success, 0 on failure.
*/
int  deck_init(CardDeck *d);

/** @brief Free memory used by a deck.
* 
* @param d Pointer to deck to free.
*/
void deck_free(CardDeck *d);

/** @brief Current number of cards.
* 
* @param d Deck pointer.
* @return Count of cards.
*/
size_t deck_size(const CardDeck *d);

/** @brief Whether deck is empty. 
* 
* @param d Deck pointer.
* @return 1 if empty or NULL, 0 otherwise.
*/
int  deck_is_empty(const CardDeck *d);

/** @brief Ensure capacity. 
* 
* @param d Deck pointer.
* @param cap Minimum capacity required.
* @return 1 on success, 0 on failure.
*/
int  deck_reserve(CardDeck *d, size_t cap);

/** @brief Push a card to the top (end). 
* 
* @param d Deck pointer.
* @param c Card to push.
* @return 1 on success, 0 on failure.
*/
int  deck_push_top(CardDeck *d, Card c);

/** @brief Pop a card from the top (end). 
* 
* @param d Deck pointer.
* @param ok Output: 1 if success, 0 if empty.
* @return The popped card.
*/
Card deck_pop_top(CardDeck *d, int *ok);

/** @brief Insert at index. 
* 
* @param d Deck pointer.
* @param idx Position to insert at.
* @param c Card to insert.
* @return 1 on success, 0 on failure.
*/
int  deck_insert_at(CardDeck *d, size_t idx, Card c);

/** @brief Remove from index. 
* 
* @param d Deck pointer.
* @param idx Position to remove from.
* @param ok Output: 1 on success, 0 on invalid index.
* @return The removed card.
*/
Card deck_remove_at(CardDeck *d, size_t idx, int *ok);

/** @brief Clear without freeing capacity. 
* 
* @param d Deck pointer.
*/
void deck_clear(CardDeck *d);

/** @brief Fill with M packs (M*52 cards). 
*
* @param d Deck pointer.
* @param packs Number of 52-card packs to add.
* @return 1 on success, 0 on failure.
*/
int  deck_fill_packs(CardDeck *d, int packs);

/** @brief Shuffle using "pull r-th from ordered to front of shuffled". 
* 
* @param ordered Source deck.
* @param shuffled Destination deck.
* @param rng Function returning random unsigned.
*/
void deck_shuffle(CardDeck *ordered, CardDeck *shuffled, unsigned (*rng)(void));

/** @brief Move top card between decks. 
* 
* @param src Source deck.
* @param dst Destination deck.
* @return 1 on success, 0 if empty.
*/
int  deck_transfer_top(CardDeck *src, CardDeck *dst);

/** @brief Move all except the top card. 
* 
* @param src Source deck.
* @param dst Destination deck.
* @return 1 on success, 0 on failure.
*/
int  deck_transfer_all_except_top(CardDeck *src, CardDeck *dst);

/** @brief Render deck to one console line. 
* 
* @param d Deck pointer.
* @param buf Output buffer.
* @param buflen Size of buffer.
*/
void deck_print_line(const CardDeck *d, char *buf, size_t buflen);

#endif /* DECK_H */
