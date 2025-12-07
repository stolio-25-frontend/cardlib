#include "cardlib/card.h"

#include <stdlib.h>

void card_init(card_t *card)
{
  if (!card)
    return;
  str_init(&card->front_content);
  str_init(&card->back_content);
}

int card_from_cstr(card_t *card, const char *front, const char *back)
{
  if (!card)
    return -1;
  card_init(card);
  if (str_from_cstr(&card->front_content, front) != 0)
  {
    card_free(card);
    return -1;
  }
  if (str_from_cstr(&card->back_content, back) != 0)
  {
    card_free(card);
    return -1;
  }
  return 0;
}

int card_set_front(card_t *card, const char *front)
{
  if (!card)
    return -1;
  return str_from_cstr(&card->front_content, front);
}

int card_set_back(card_t *card, const char *back)
{
  if (!card)
    return -1;
  return str_from_cstr(&card->back_content, back);
}

int card_copy(card_t *dest, const card_t *src)
{
  if (!dest || !src)
    return -1;
  if (str_copy(&dest->front_content, &src->front_content) != 0)
  {
    return -1;
  }
  if (str_copy(&dest->back_content, &src->back_content) != 0)
  {
    return -1;
  }
  return 0;
}

void card_clear(card_t *card)
{
  if (!card)
    return;
  str_clear(&card->front_content);
  str_clear(&card->back_content);
}

void card_free(card_t *card)
{
  if (!card)
    return;
  str_free(&card->front_content);
  str_free(&card->back_content);
}
