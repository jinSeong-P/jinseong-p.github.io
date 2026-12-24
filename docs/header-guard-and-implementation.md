# 헤더 가드와 구현 매크로

stb 계열 단일 헤더 라이브러리처럼, 헤더 파일 하나에 **선언부**와 **구현부**를 나눠 담는 방식.

## 구조

```c
#ifndef MYLIB_H_                 // 문 1: 선언부 중복 방지 (헤더 가드)
#define MYLIB_H_
/* ... 함수 원형, typedef, 매크로 ... */
#endif

#ifdef MYLIB_IMPLEMENTATION      // 문 2: 구현부 출력 스위치
/* ... 함수 본문 ... */
#endif
```

- 헤더 가드는 한 `.c` 파일(번역 단위) 안에서 선언이 두 번 나오지 않게 한다.
- 구현부는 헤더 가드 **밖에** 두고 `#ifdef MYLIB_IMPLEMENTATION`으로만 감싼다.

## 구현부를 가드 밖에 두는 이유

include 순서 때문에 필요하다. `x.h`가 자기 선언에 `mylib.h` 타입이 필요해 먼저 include하고, `x.c`가 나중에 구현을 받으려고 다시 include하는 경우를 보자.

```c
/* x.c */
#include "x.h"                 // 여기서 mylib.h 첫 진입 (매크로 없음) → 선언만
#define MYLIB_IMPLEMENTATION
#include "mylib.h"            // 재진입 → 구현부 출력
```

- 구현부가 가드 안에 있으면 두 번째 include가 통째로 건너뛰어져 구현이 영영 출력되지 않는다 (링크 오류).
- 가드 밖에 있으면 선언부만 건너뛰고 구현부는 출력된다.

## 사용 규칙

- `#define LIB_IMPLEMENTATION`은 구현을 담당할 **`.c` 파일 한 곳에만** 쓴다. 다른 파일은 define 없이 include해서 선언만 받는다.
- 헤더 파일에 `#define LIB_IMPLEMENTATION`을 넣지 않는다. 여러 `.c`가 include하면 구현이 여러 벌 생긴다.
- 구현 담당 `.c`에서도 define 후 include는 한 번만 한다. 구현부는 자체 중복 가드가 없어 두 번 처리되면 재정의 오류가 난다.
- 매크로는 번역 단위별로 독립이라 헤더/전처리기가 다른 `.c`의 define 여부를 알 수 없다. 중복 정의는 링커가 `multiple definition` 오류로 잡아준다.
- 매크로 이름은 라이브러리마다 다르다 (`nob.h`는 `NOB_IMPLEMENTATION`, `stb_image.h`는 `STB_IMAGE_IMPLEMENTATION`).

## 이 저장소의 예

- `nob.h`: 선언부는 `#ifndef NOB_H_` ... `#endif`, 구현부는 그 아래 `#ifdef NOB_IMPLEMENTATION` ... `#endif` (v3.11.0 기준 105–1013행, 1015–2996행).
- `nob.c`: 맨 위에서 `#define NOB_IMPLEMENTATION` 후 `#include "nob.h"`.
- 참고: `nob.h`는 `NOBDEF`를 `static inline`으로 재정의할 수 있다. 그렇게 하면 구현을 여러 `.c`에 펼쳐도 링크 오류는 나지 않지만 `.c`마다 사본과 상태가 생긴다.
