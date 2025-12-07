#pragma once

#include "string.h"

typedef struct card
{
  str_t front_content;
  str_t back_content;
} card_t;

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * 카드 구조체를 초기화하여, 카드 구조체의 문자열 필드를 사용 가능한 상태로 만듭니다.
 * @param card 초기화할 카드 구조체의 포인터
 */
void card_init(card_t *card);

/**
 * 주어진 앞면과 뒷면 문자열을 사용하여 카드를 생성합니다.
 * @param card 생성할 카드 구조체의 포인터
 * @param front 카드의 앞면 문자열
 * @param back 카드의 뒷면 문자열
 * @return 성공 시 0, 실패 시 -1
 */
int card_from_cstr(card_t *card, const char *front, const char *back);

/**
 * 카드의 앞면 문자열을 설정합니다.
 * @param card 문자열을 설정할 카드 구조체의 포인터
 * @param front 설정할 앞면 문자열
 * @return 성공 시 0, 실패 시 -1
 */
int card_set_front(card_t *card, const char *front);

/**
 * 카드의 뒷면 문자열을 설정합니다.
 * @param card 문자열을 설정할 카드 구조체의 포인터
 * @param back 설정할 뒷면 문자열
 * @return 성공 시 0, 실패 시 -1
 */
int card_set_back(card_t *card, const char *back);

/**
 * 카드 구조체를 복사합니다.
 * @param dest 복사 대상 카드 구조체의 포인터
 * @param src 복사할 원본 카드 구조체의 포인터
 * @return 성공 시 0, 실패 시 -1
 */
int card_copy(card_t *dest, const card_t *src);

/**
 * 카드 구조체의 문자열 필드를 초기화합니다.
 * @param card 초기화할 카드 구조체의 포인터
 */
void card_clear(card_t *card);

/**
 * 카드 구조체의 문자열 필드를 해제하고 초기화합니다.
 * @param card 해제할 카드 구조체의 포인터
 */
void card_free(card_t *card);

#ifdef __cplusplus
}
#endif
