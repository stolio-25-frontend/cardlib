#pragma once

#include <stddef.h>
#include <stdint.h>

#include "cardlib/card.h"

/* 유닉스 타임스탬프 (1970-01-01T00:00:00Z 이후로 지난 시각을 초 단위로 저장) */
typedef uint64_t card_time_t;

typedef struct card_desc {
  card_t      content;      /* 카드 내용 */
  card_time_t reveal_after; /* UTC Unix timestamp */
} card_desc_t;

typedef struct deck {
  card_desc_t *items;      /* 카드 목록 */
  size_t       count;      /* 카드 개수 */
  size_t       capacity;   /* 할당된 용량 */
} deck_t;

/**
 * deck_request_next() 호출 시 함수의 행위 결과를 나타내는 열거형 타입입니다.
 */
typedef enum deck_next_state {
  DECK_NEXT_SELECTED = 0,  /* 카드가 선택된 상태 */
  DECK_NEXT_EMPTY,         /* 카드가 없는 상태 */
  DECK_NEXT_LOCKED         /* 카드가 잠긴(=현 시각 기준 더 이상 선택 가능한 카드가 없음) 상태 */
} deck_next_state_t;

/**
 * deck_request_next() 호출 시 반환되는 결과를 나타내는 구조체입니다.
 */
typedef struct deck_next_result {
  deck_next_state_t state;
  card_desc_t      *card;   /* pointer into deck storage (NULL unless SELECTED/LOCKED) */
  size_t            index;  /* index in deck, SIZE_MAX if unavailable */
} deck_next_result_t;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * 카드 설명 구조체를 초기화합니다.
 * @param desc 초기화할 카드 설명 구조체의 포인터
 */
void card_desc_init(card_desc_t *desc);

/**
 * 카드 설명 구조체를 주어진 카드 구조체와 타임스탬프를 사용하여 생성합니다.
 * @param desc 생성할 카드 설명 구조체의 포인터
 * @param card 카드 구조체의 포인터
 * @param reveal_after 카드가 공개될 시각의 유닉스 타임스탬프
 * @return 성공 시 0, 실패 시 -1
 */
int  card_desc_from_card(card_desc_t *desc, const card_t *card, card_time_t reveal_after);

/**
 * 카드 설명 구조체를 주어진 앞면과 뒷면 문자열 및 타임스탬프를 사용하여 생성합니다.
 * @param desc 생성할 카드 설명 구조체의 포인터
 * @param front 카드의 앞면 문자열
 * @param back 카드의 뒷면 문자열
 * @param reveal_after 카드가 공개될 시각의 유닉스 타임스탬프
 * @return 성공 시 0, 실패 시 -1
 */
int  card_desc_from_cstr(card_desc_t *desc, const char *front, const char *back, card_time_t reveal_after);

/**
 * 카드 설명 구조체를 복사합니다.
 * @param dest 복사 대상 카드 설명 구조체의 포인터
 * @param src 복사할 원본 카드 설명 구조체의 포인터
 * @return 성공 시 0, 실패 시 -1
 */
int  card_desc_copy(card_desc_t *dest, const card_desc_t *src);

/**
 * 카드 설명 구조체를 초기화합니다.
 * @param desc 초기화할 카드 설명 구조체의 포인터
 */
void card_desc_clear(card_desc_t *desc);

/**
 * 카드 설명 구조체를 해제하고 초기화합니다.
 * @param desc 해제할 카드 설명 구조체의 포인터
 */
void card_desc_free(card_desc_t *desc);

/**
 * 덱 구조체를 초기화합니다.
 * @param deck 초기화할 덱 구조체의 포인터
 */
void deck_init(deck_t *deck);

/**
 * 덱 구조체를 초기화하고 모든 카드를 제거합니다.
 * @param deck 초기화할 덱 구조체의 포인터
 */
void deck_clear(deck_t *deck);

/**
 * 덱 구조체를 해제하고 모든 카드를 제거합니다.
 * @param deck 해제할 덱 구조체의 포인터
 */
void deck_free(deck_t *deck);

/**
 * 덱에 포함된 카드의 개수를 반환합니다.
 * @param deck 덱 구조체의 포인터
 * @return 덱에 포함된 카드의 개수
 */
size_t deck_size(const deck_t *deck);

/**
 * 덱의 용량을 예약합니다.
 * @param deck 덱 구조체의 포인터
 * @param capacity 예약할 용량
 * @return 성공 시 0, 실패 시 -1
 */
int deck_reserve(deck_t *deck, size_t capacity);

/**
 * 덱에 카드를 추가합니다.
 * @param deck 덱 구조체의 포인터
 * @param card 추가할 카드 설명 구조체의 포인터
 * @return 성공 시 0, 실패 시 -1
 */
int deck_add_card(deck_t *deck, const card_desc_t *card);

/**
 * 덱에 앞면과 뒷면 문자열 및 타임스탬프를 사용하여 카드를 추가합니다.
 * @param deck 덱 구조체의 포인터
 * @param front 카드의 앞면 문자열
 * @param back 카드의 뒷면 문자열
 * @param reveal_after 카드가 공개될 시각의 유닉스 타임스
 */
int deck_add_card_cstr(deck_t *deck, const char *front, const char *back, card_time_t reveal_after);

/**
 * 덱에서 지정된 인덱스의 카드를 사이클하여 덱의 맨 뒤로 이동시키고, 다음 공개 시각을 설정합니다.
 * @param deck 덱 구조체의 포인터
 * @param index 사이클할 카드의 인덱스
 * @param next_reveal_after 카드의 다음 공개 시각의 유닉스 타임스탬프
 * @return 성공 시 0, 실패 시 -1
 */
int deck_cycle_card(deck_t *deck, size_t index, card_time_t next_reveal_after);

/**
 * 덱에서 다음으로 공개할 카드를 요청합니다.
 * @param deck 덱 구조체의 포인터
 * @param now 현재 시각의 유닉스 타임스탬프
 * @return 덱에서 다음으로 공개할 카드에 대한 정보가 담긴 deck_next_result_t 구조체
 */
deck_next_result_t deck_request_next(deck_t *deck, card_time_t now);

#ifdef __cplusplus
}
#endif
