#include "cardlib/string.h"

#include <stdlib.h>
#include <string.h>

#define CARDLIB_MIN_CAPACITY 16

static size_t next_capacity(size_t requested)
{
  size_t cap = CARDLIB_MIN_CAPACITY;
  while (cap < requested)
  {
    cap *= 2;
  }
  return cap;
}

static int str_ensure_capacity(str_t *s, size_t min_capacity)
{
  if (s->capacity >= min_capacity)
  {
    return 0;
  }
  size_t new_cap = next_capacity(min_capacity);
  char *new_data = (char *)realloc(s->data, new_cap);
  if (!new_data)
  {
    return -1;
  }
  s->data = new_data;
  s->capacity = new_cap;
  return 0;
}

void str_init(str_t *s)
{
  if (!s)
    return;
  s->data = NULL;
  s->size = 0;
  s->capacity = 0;
}

int str_from_cstr(str_t *s, const char *src)
{
  if (!s)
    return -1;
  str_clear(s);
  if (!src)
    src = "";
  size_t len = strlen(src);
  if (str_ensure_capacity(s, len + 1) != 0)
  {
    return -1;
  }
  memcpy(s->data, src, len + 1);
  s->size = len;
  return 0;
}

int str_reserve(str_t *s, size_t capacity)
{
  if (!s)
    return -1;
  if (capacity == 0)
    capacity = 1;
  return str_ensure_capacity(s, capacity);
}

int str_append(str_t *s, const char *suffix)
{
  if (!s || !suffix)
    return -1;
  size_t suffix_len = strlen(suffix);
  size_t new_size = s->size + suffix_len;
  if (str_ensure_capacity(s, new_size + 1) != 0)
  {
    return -1;
  }
  memcpy(s->data + s->size, suffix, suffix_len + 1);
  s->size = new_size;
  return 0;
}

int str_copy(str_t *dest, const str_t *src)
{
  if (!dest || !src)
    return -1;
  if (str_ensure_capacity(dest, src->size + 1) != 0)
  {
    return -1;
  }
  memcpy(dest->data, src->data ? src->data : "", src->size + 1);
  dest->size = src->size;
  return 0;
}

void str_clear(str_t *s)
{
  if (!s)
    return;
  if (s->data)
  {
    s->data[0] = '\0';
  }
  s->size = 0;
}

void str_free(str_t *s)
{
  if (!s)
    return;
  free(s->data);
  s->data = NULL;
  s->size = 0;
  s->capacity = 0;
}

const char *str_cstr(const str_t *s)
{
  return (s && s->data) ? s->data : "";
}

bool str_is_empty(const str_t *s)
{
  return !s || s->size == 0;
}
