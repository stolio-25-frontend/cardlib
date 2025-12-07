#include "cardlib/deck.h"

#include <stdlib.h>

static int deck_ensure_capacity(deck_t *deck, size_t min_capacity);
static void card_desc_swap(card_desc_t *a, card_desc_t *b);

void card_desc_init(card_desc_t *desc)
{
  if (!desc)
    return;
  card_init(&desc->content);
  desc->reveal_after = 0;
}

int card_desc_from_card(card_desc_t *desc, const card_t *card, card_time_t reveal_after)
{
  if (!desc || !card)
    return -1;
  card_desc_clear(desc);
  if (card_copy(&desc->content, card) != 0)
  {
    return -1;
  }
  desc->reveal_after = reveal_after;
  return 0;
}

int card_desc_from_cstr(card_desc_t *desc, const char *front, const char *back, card_time_t reveal_after)
{
  if (!desc)
    return -1;
  card_desc_clear(desc);
  if (card_from_cstr(&desc->content, front, back) != 0)
  {
    return -1;
  }
  desc->reveal_after = reveal_after;
  return 0;
}

int card_desc_copy(card_desc_t *dest, const card_desc_t *src)
{
  if (!dest || !src)
    return -1;
  if (card_copy(&dest->content, &src->content) != 0)
  {
    return -1;
  }
  dest->reveal_after = src->reveal_after;
  return 0;
}

void card_desc_clear(card_desc_t *desc)
{
  if (!desc)
    return;
  card_clear(&desc->content);
  desc->reveal_after = 0;
}

void card_desc_free(card_desc_t *desc)
{
  if (!desc)
    return;
  card_free(&desc->content);
  card_init(&desc->content);
  desc->reveal_after = 0;
}

void deck_init(deck_t *deck)
{
  if (!deck)
    return;
  deck->items = NULL;
  deck->count = 0;
  deck->capacity = 0;
}

void deck_clear(deck_t *deck)
{
  if (!deck)
    return;
  for (size_t i = 0; i < deck->count; ++i)
  {
    card_desc_free(&deck->items[i]);
  }
  deck->count = 0;
}

void deck_free(deck_t *deck)
{
  if (!deck)
    return;
  deck_clear(deck);
  free(deck->items);
  deck->items = NULL;
  deck->capacity = 0;
}

size_t deck_size(const deck_t *deck)
{
  return deck ? deck->count : 0;
}

int deck_reserve(deck_t *deck, size_t capacity)
{
  if (!deck)
    return -1;
  return deck_ensure_capacity(deck, capacity);
}

int deck_add_card(deck_t *deck, const card_desc_t *card)
{
  if (!deck || !card)
    return -1;
  if (deck_ensure_capacity(deck, deck->count + 1) != 0)
  {
    return -1;
  }
  card_desc_t *slot = &deck->items[deck->count];
  card_desc_clear(slot);
  if (card_desc_copy(slot, card) != 0)
  {
    return -1;
  }
  deck->count++;
  return 0;
}

int deck_add_card_cstr(deck_t *deck, const char *front, const char *back, card_time_t reveal_after)
{
  if (!deck)
    return -1;
  card_desc_t temp;
  card_desc_init(&temp);
  if (card_desc_from_cstr(&temp, front, back, reveal_after) != 0)
  {
    card_desc_free(&temp);
    return -1;
  }
  int rc = deck_add_card(deck, &temp);
  card_desc_free(&temp);
  return rc;
}

int deck_cycle_card(deck_t *deck, size_t index, card_time_t next_reveal_after)
{
  if (!deck || index >= deck->count)
    return -1;

  deck->items[index].reveal_after = next_reveal_after;

  if (deck->count <= 1 || index == deck->count - 1)
  {
    return 0;
  }

  for (size_t i = index; i + 1 < deck->count; ++i)
  {
    card_desc_swap(&deck->items[i], &deck->items[i + 1]);
  }

  return 0;
}

deck_next_result_t deck_request_next(deck_t *deck, card_time_t now)
{
  deck_next_result_t result = {
      .state = DECK_NEXT_EMPTY,
      .card = NULL,
      .index = SIZE_MAX};

  if (!deck || deck->count == 0)
  {
    return result;
  }

  size_t ready_index = SIZE_MAX;
  for (size_t i = 0; i < deck->count; ++i)
  {
    if (deck->items[i].reveal_after <= now)
    {
      if (ready_index == SIZE_MAX ||
          deck->items[i].reveal_after < deck->items[ready_index].reveal_after)
      {
        ready_index = i;
      }
    }
  }

  if (ready_index != SIZE_MAX)
  {
    result.state = DECK_NEXT_SELECTED;
    result.card = &deck->items[ready_index];
    result.index = ready_index;
    return result;
  }

  size_t soonest_index = 0;
  for (size_t i = 1; i < deck->count; ++i)
  {
    if (deck->items[i].reveal_after < deck->items[soonest_index].reveal_after)
    {
      soonest_index = i;
    }
  }

  result.state = DECK_NEXT_LOCKED;
  result.card = &deck->items[soonest_index];
  result.index = soonest_index;
  return result;
}

static int deck_ensure_capacity(deck_t *deck, size_t min_capacity)
{
  if (deck->capacity >= min_capacity)
  {
    return 0;
  }

  size_t new_capacity = deck->capacity ? deck->capacity : 4;
  while (new_capacity < min_capacity)
  {
    new_capacity *= 2;
  }

  card_desc_t *new_items = (card_desc_t *)realloc(deck->items, new_capacity * sizeof(card_desc_t));
  if (!new_items)
  {
    return -1;
  }

  for (size_t i = deck->capacity; i < new_capacity; ++i)
  {
    card_desc_init(&new_items[i]);
  }

  deck->items = new_items;
  deck->capacity = new_capacity;
  return 0;
}

static void card_desc_swap(card_desc_t *a, card_desc_t *b)
{
  if (!a || !b || a == b)
    return;
  card_desc_t temp = *a;
  *a = *b;
  *b = temp;
}
