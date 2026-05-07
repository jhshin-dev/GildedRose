# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Git 커밋

커밋 메시지 작성 시 반드시 `docs/COMMIT_CONVENTION.md`를 따른다.

## 빌드

MSBuild(Visual Studio 18, v145 툴셋)를 사용한다.

```bash
"/c/Program Files/Microsoft Visual Studio/18/Community/MSBuild/Current/Bin/MSBuild.exe" GildedRose.sln -p:Configuration=Debug -p:Platform=x64 -t:Build -v:minimal
```

출력 바이너리: `x64\Debug\GildedRose.exe`

## 테스트 실행

Debug 빌드에서 `main()`이 자동으로 Google Mock 테스트 러너를 실행한다.

```bash
./x64/Debug/GildedRose.exe
```

테스트 파일: `gilded_rose_test.cpp` — `TEST(GildedRoseTest, ...)` 매크로로 작성한다.

## 코드 커버리지

```
OpenCppCoverage.exe --sources C:\reviewer\GildedRose\cpp --export_type=html:coverage -- C:\reviewer\GildedRose\cpp\x64\Debug\GildedRose.exe
```

결과 리포트는 `.\coverage\` 디렉토리에 HTML로 생성된다. 진입점은 `coverage\index.html`, 모듈별 상세는 `coverage\Modules\GildedRose.html`, 소스 파일별 라인 커버리지는 `coverage\Modules\GildedRose\*.html`에서 확인한다.

## 아키텍처

### 핵심 구조

- `gilded_rose.h` — `Item`(name, sellIn, quality)과 `GildedRose` 클래스 선언. **`Item` 클래스와 `items` 속성은 수정 불가** (요구사항 제약).
- `gilded_rose.cpp` — `GildedRose::updateQuality()` 구현. 매일 호출되어 전체 아이템 목록의 sellIn/quality를 갱신한다.
- `gilded_rose_test.cpp` — Google Mock 기반 단위 테스트.
- `main.cpp` — `#ifdef _DEBUG`로 분기: Debug 빌드는 테스트 러너, Release 빌드는 30일치 시뮬레이션 출력.

### 아이템 업데이트 규칙

`updateQuality()`는 아이템 이름으로 분기하는 단일 루프 구조이다.

| 아이템 | 규칙 |
|---|---|
| 일반 아이템 | sellIn, quality 매일 1씩 감소. sellIn < 0이면 quality 추가 1 감소 |
| Aged Brie | quality 매일 1 증가. sellIn < 0이면 추가 1 증가. 최대 50 |
| Sulfuras, Hand of Ragnaros | sellIn, quality 변화 없음. quality는 항상 80 |
| Backstage passes | sellIn > 10: +1, 6~10일: +2, 1~5일: +3. sellIn < 0이면 quality = 0 |
| Conjured | 이름이 "Conjured"로 시작하는 모든 아이템. sellIn > 0: quality −2. sellIn ≤ 0 업데이트 후: 추가 −2 (합계 −4). 최소 0 |

quality는 0 미만이 될 수 없고 50을 초과할 수 없다(Sulfuras 제외).

### 의존성

NuGet 패키지 `gmock.1.11.0`을 사용하며, `packages\` 디렉토리에 포함되어 있다. 별도 패키지 복원 불필요.

## 리팩토링 계획 및 작업 프로세스

### 계획 문서

- 전체 리팩토링 계획: `docs/PLAN.md`
- Phase별 Design 문서: `docs/phase-N-design.md` (N = 0, 1, 2, 3, 4, 5)

### Phase별 작업 순서

각 Phase는 반드시 아래 4단계 순서를 따른다.

1. **Design 문서 작성** — `docs/phase-N-design.md`에 변경 의도, 범위, Before/After 코드 스케치 작성
2. **사람이 Design 문서 검토** — 승인 전까지 구현 금지
3. **구현** — Design 문서대로 코드 작성, 빌드 + 테스트 그린 확인
4. **사람이 코드 검토** — 승인 후 다음 Phase로 이동
