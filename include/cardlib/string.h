#pragma once

#include <stddef.h>
#include <stdbool.h>

/**
 * 가변 길이 문자열을 나타내는 구조체입니다.
 * UTF-8 인코딩을 사용하며, 버퍼는 항상 NUL 문자('\0')로 종료됩니다.
 */
typedef struct string
{
  char *data;      /* char 배열을 가리키는 포인터 */
  size_t size;     /* NUL 종료 문자를 제외한 바이트 수 */
  size_t capacity; /* NUL 종료 문자를 포함한 할당된 바이트 수 */
} str_t;

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * 문자열 구조체를 초기화합니다.
 * @param s 초기화할 문자열 구조체의 포인터
 */
void str_init(str_t *s);

/**
 * C 문자열로부터 문자열 구조체를 생성합니다.
 * @param s 생성할 문자열 구조체의 포인터
 * @param src 원본 C 문자열
 * @return 성공 시 0, 실패 시 -1
 */
int str_from_cstr(str_t *s, const char *src);

/**
 * 문자열 구조체의 용량을 예약합니다.
 * @param s 문자열 구조체의 포인터
 * @param capacity 예약할 용량
 * @return 성공 시 0, 실패 시 -1
 */
int str_reserve(str_t *s, size_t capacity);

/**
 * 문자열 구조체에 접미사를 추가합니다.
 * @param s 문자열 구조체의 포인터
 * @param suffix 추가할 접미사 C 문자열
 * @return 성공 시 0, 실패 시 -1
 */
int str_append(str_t *s, const char *suffix);

/**
 * 문자열 구조체를 복사합니다.
 * @param dest 복사 대상 문자열 구조체의 포인터
 * @param src 복사할 원본 문자열 구조체의 포인터
 * @return 성공 시 0, 실패 시 -1
 */
int str_copy(str_t *dest, const str_t *src);

/**
 * 문자열 구조체를 초기화합니다.
 * @param s 초기화할 문자열 구조체의 포인터
 */
void str_clear(str_t *s);

/**
 * 문자열 구조체를 해제하고 초기화합니다.
 * @param s 해제할 문자열 구조체의 포인터
 */
void str_free(str_t *s);

/**
 * 문자열 구조체의 내부 C 문자열을 반환합니다.
 * @param s 문자열 구조체의 포인터
 * @return 내부 C 문자열
 */
const char *str_cstr(const str_t *s);

/**
 * 문자열 구조체가 비어있는지 확인합니다.
 * @param s 문자열 구조체의 포인터
 * @return 비어있으면 true, 그렇지 않으면 false
 */
bool str_is_empty(const str_t *s);

#ifdef __cplusplus
}
#endif
