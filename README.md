# cardlib

```sh
# 빌드할 폴더 생성
mkdir build

# 빌드
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

# 실행
./build/cardlib_runtime
```

```sh
# Ensure emsdk environment is active
# source /path/to/emsdk_env.sh

emcmake cmake -S . -B build-wasm -DCMAKE_BUILD_TYPE=Release
cmake --build build-wasm --target cardlib
```

## 로컬의 다른 프로젝트에서 cardlib 사용하기

1. cardlib을 로컬에 설치
```sh
cmake -S cardlib -B cardlib/build -DCMAKE_BUILD_TYPE=Release

cmake --build cardlib/build --target install

# 혹은
cmake --build cardlib/build --target install --prefix /(커스텀경로지정)
```

2. CMake 프로젝트 생성

`./CMakeLists.txt`
```cmake
cmake_minimum_required(VERSION 3.16)
project(my_app C)

find_package(cardlib 0.1 REQUIRED CONFIG)

add_executable(my_app src/main.c)
target_link_libraries(my_app PRIVATE cardlib::cardlib)
```

`./src/main.c`
```c
#include <stdio.h>
#include <time.h>

#include <cardlib/cardlib.h>

int main(void) {
  deck_t deck;
  deck_init(&deck);

  card_time_t now = (card_time_t)time(NULL);
  deck_add_card_cstr(&deck, "Question?", "Answer!", now);

  deck_next_result_t next = deck_request_next(&deck, now);
  if (next.state == DECK_NEXT_SELECTED) {
    printf("Front: %s\n", str_cstr(&next.card->content.front_content));
    deck_cycle_card(&deck, next.index, now + 600);
  }

  deck_free(&deck);
  return 0;
}
```

3. 빌드 및 실행
```sh
mkdir build
cmake -S my-app -B build
# 2. 설치 과정에서 커스텀 경로에 설치한 경우 아래와 같이 경로 지정
cmake -S my-app -B build -DCMAKE_PREFIX_PATH=/(커스텀경로)
cmake --build build
```
