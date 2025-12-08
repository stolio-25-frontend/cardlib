#include <inttypes.h>
#include <stdio.h>
#include <time.h>

#include "cardlib/cardlib.h"

static void print_card(const char *label, const card_desc_t *desc, card_time_t now)
{
  printf("%s\n", label);
  printf("  Front : %s\n", str_cstr(&desc->content.front_content));
  printf("  Back  : %s\n", str_cstr(&desc->content.back_content));
  printf("  Reveal at (Unix s): %" PRIu64 "\n", (uint64_t)desc->reveal_after);
  printf("  now (simulated): %" PRIu64 "\n", (uint64_t)now);
}

int main(void)
{
  deck_t deck;
  deck_init(&deck);

  card_time_t now = (card_time_t)time(NULL);

  deck_add_card_cstr(&deck, "Capital of France?", "Paris", now);
  deck_add_card_cstr(&deck, "2 + 2?", "4", now);
  deck_add_card_cstr(&deck, "Water formula?", "H2O", now);
  deck_add_card_cstr(&deck, "Largest planet?", "Jupiter", now + 3600);
  deck_add_card_cstr(&deck, "Binary of 10?", "1010", now + 600);

  /* 여러 번의 복습 요청을 반복, 시간은 1회 반복 과정마다 100초가 흐르도록 함 */
  now = (card_time_t)time(NULL);
  for (int i = 0; i < 10; i++)
  {
    deck_next_result_t next = deck_request_next(&deck, now);

    if (next.state == DECK_NEXT_SELECTED)
    {
      print_card("Ready card:", next.card, now);

      /* 카드가 표시된 후 5분 후에 다시 나타나도록 스케줄하고 뒤로 이동합니다. */
      card_time_t future = now + 500;
      deck_cycle_card(&deck, next.index, future);
    }
    else if (next.state == DECK_NEXT_LOCKED)
    {
      print_card("Soonest upcoming card:", next.card, now);

      now = next.card->reveal_after;
    }
    else
    {
      printf("Deck empty.\n");
      break;
    }

    now += 100;
  }

  deck_free(&deck);
  return 0;
}
