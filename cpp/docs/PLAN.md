# GildedRose C++ 리팩토링 계획

## 현황 분석

### 문제점

`gilded_rose.cpp`의 `updateQuality()`는 단일 함수 안에 아이템 종류별 분기가 깊게 중첩된 if-else로 구현되어 있다.

- 중첩 깊이 최대 5단계
- 아이템 이름을 문자열 비교로 직접 분기 (매직 스트링)
- `items[i]`를 반복 접근 (가독성 저하)
- Conjured 아이템 미구현
- 테스트가 trivial한 케이스 1개만 존재

### 불변 제약

- `Item` 클래스(name, sellIn, quality 필드)와 `items` 속성은 수정 불가
- `GildedRose::updateQuality()` 외부 인터페이스는 유지

---

## 단계별 계획

### Phase 0 — Golden Master Test

Release 빌드의 30일 시뮬레이션 출력을 스냅샷으로 고정한다.
단위 테스트(Phase 1)가 검증하지 못하는 **의도치 않은 동작 변경**을 빌드 수준에서 감지하는 회귀 방지망이다.

- `docs/golden_master.txt` — Release 빌드 출력 캡처 (신규)
- `gilded_rose_test.cpp` — `GoldenMaster` 비교 테스트 1건 추가
- `gilded_rose.cpp` / `main.cpp` — 변경 없음

상세 설계: `docs/phase-0-design.md`

---

### Phase 1 — 안전망: 단위 테스트 작성 (현재 구현 동결)

리팩토링 전 현재 동작을 완전히 커버하는 테스트를 작성한다.
테스트가 그린 상태에서 리팩토링을 시작하며, 각 단계마다 테스트를 통과해야 다음 단계로 진행한다.

#### 1-1. 일반 아이템 (Normal Item)

| 케이스 | 입력 | 기대 결과 |
|---|---|---|
| 평상시 하락 | sellIn=10, quality=20 | sellIn=9, quality=19 |
| sellIn 만료 후 2배 하락 | sellIn=0, quality=20 | sellIn=-1, quality=18 |
| quality 0 미만 방지 | sellIn=5, quality=0 | quality=0 |
| quality 0 상태에서 만료 | sellIn=0, quality=0 | quality=0 |

#### 1-2. Aged Brie

| 케이스 | 입력 | 기대 결과 |
|---|---|---|
| 평상시 quality 증가 | sellIn=5, quality=10 | quality=11 |
| sellIn 만료 후 2배 증가 | sellIn=0, quality=10 | quality=12 |
| quality 상한 50 | sellIn=5, quality=50 | quality=50 |
| 만료 후 quality 상한 49 | sellIn=0, quality=49 | quality=50 (최대 1 추가) |

#### 1-3. Sulfuras, Hand of Ragnaros

| 케이스 | 입력 | 기대 결과 |
|---|---|---|
| sellIn 불변 | sellIn=5, quality=80 | sellIn=5 |
| quality 불변 | sellIn=5, quality=80 | quality=80 |

#### 1-4. Backstage passes

| 케이스 | 입력 | 기대 결과 |
|---|---|---|
| 10일 초과 | sellIn=15, quality=20 | quality=21 |
| sellIn=11 (경계) | sellIn=11, quality=20 | quality=21 |
| sellIn=10 (경계 진입) | sellIn=10, quality=20 | quality=22 |
| 6~10일 | sellIn=7, quality=20 | quality=22 |
| sellIn=6 (경계) | sellIn=6, quality=20 | quality=22 |
| sellIn=5 (경계 진입) | sellIn=5, quality=20 | quality=23 |
| 1~5일 | sellIn=3, quality=20 | quality=23 |
| 공연 당일 sellIn=1 | sellIn=1, quality=20 | quality=23 |
| 공연 직후 sellIn=0 | sellIn=0, quality=20 | quality=0 |
| quality 상한 (10일 구간) | sellIn=8, quality=49 | quality=50 |
| quality 상한 (5일 구간) | sellIn=3, quality=49 | quality=50 |

#### 1-5. Conjured (미구현 확인용 — 실패 테스트)

현재 미구현이므로 `DISABLED_` 접두어로 작성해 둔다.
Phase 4에서 활성화한다.

---

### Phase 2 — 소규모 리팩토링: 가독성 개선 (동작 불변)

테스트를 통과 유지하면서 내부 코드만 정리한다.

#### 2-1. 인덱스 기반 루프 → 범위 기반 for

```cpp
// before
for (int i = 0; i < items.size(); i++) { items[i].quality ... }

// after
for (auto& item : items) { item.quality ... }
```

#### 2-2. 매직 스트링 → 이름 있는 bool 지역 변수

```cpp
bool isAgedBrie       = item.name == "Aged Brie";
bool isBackstagePass  = item.name == "Backstage passes to a TAFKAL80ETC concert";
bool isSulfuras       = item.name == "Sulfuras, Hand of Ragnaros";
```

#### 2-3. `quality = quality - quality` → `quality = 0`

의도를 명확히 한다.

---

### Phase 3 — 중규모 리팩토링: 로직 분리

#### 3-1. quality 경계 헬퍼 인라인화

```cpp
auto clampQuality = [](int q) { return std::clamp(q, 0, 50); };
```

#### 3-2. 아이템 타입별 업데이트 함수 추출

`updateQuality()` 내부에서 아래 정적 함수를 호출하는 구조로 분리한다.

```
static void updateNormal(Item& item);
static void updateAgedBrie(Item& item);
static void updateSulfuras(Item& item);   // no-op
static void updateBackstagePass(Item& item);
```

`updateQuality()`는 타입 판별 + 디스패치만 담당한다.

---

### Phase 4 — 대규모 리팩토링: 다형성 도입 + Conjured 구현

> **주의**: 외부 인터페이스(`GildedRose`, `Item`)를 변경하지 않고 내부에서만 전략 패턴을 적용한다.

#### 4-1. `ItemUpdater` 전략 인터페이스 도입

```cpp
struct ItemUpdater {
    virtual void update(Item& item) const = 0;
    virtual ~ItemUpdater() = default;
};
```

#### 4-2. 각 타입별 Updater 구현

- `NormalUpdater`
- `AgedBrieUpdater`
- `SulfurasUpdater`
- `BackstagePassUpdater`
- `ConjuredUpdater` ← **Conjured 아이템 구현**

#### 4-3. `updateQuality()`에서 팩토리로 Updater 선택

```cpp
static const ItemUpdater& getUpdater(const std::string& name);
```

#### 4-4. Conjured 테스트 활성화

`DISABLED_Conjured*` 테스트에서 `DISABLED_` 접두어를 제거하고 그린으로 통과시킨다.

---

### Phase 5 — Conjured 테스트 보강 및 동작 문서화

Phase 4에서 `ConjuredUpdater` 구현과 기본 테스트 3건(quality -2, 만료 후 -4, 음수 방지)은 완료됐다.
그러나 Conjured 고유의 경계 케이스와 이름 매칭 규칙이 테스트로 명시되지 않은 채 코드에만 묻혀 있다.
이 Phase는 구현 변경 없이 **테스트와 문서**만 추가해 Conjured 동작을 완전히 명문화한다.

#### 5-1. 동작 명세 문서화

`docs/phase-5-design.md`에 Conjured 규칙을 빠짐없이 기술한다.

| 케이스 | 입력 (sellIn, quality) | 기대 quality |
|---|---|---|
| 평상시 2 감소 | 5, 10 | 8 |
| sellIn 만료 전날 (sellIn=1) | 1, 10 | 8, sellIn=0 |
| 만료 당일 (sellIn=0) → 만료 후 4 감소 | 0, 10 | 6 |
| 만료 후 (sellIn=-1) → 4 감소 | -1, 10 | 6 |
| quality 1 → 음수 방지 | 5, 1 | 0 |
| quality 2, 만료 당일 → 음수 방지 | 0, 2 | 0 |
| quality 3, 만료 당일 → 음수 방지 | 0, 3 | 0 |
| quality 0 → 변화 없음 | 5, 0 | 0 |
| quality 50 → 정상 감소 | 5, 50 | 48 |

#### 5-2. 이름 매칭 규칙 명세

`getUpdater()`의 `rfind("Conjured", 0) == 0` 매칭 방식을 명문화한다.

| 아이템 이름 | Updater |
|---|---|
| `"Conjured Mana Cake"` | ConjuredUpdater |
| `"Conjured Item"` | ConjuredUpdater |
| `"Conjured"` (이름 자체) | ConjuredUpdater |
| `"conjured Mana Cake"` (소문자) | NormalUpdater — 대소문자 구분 |
| `"Not Conjured"` | NormalUpdater — prefix 불일치 |

#### 5-3. 누락 테스트 추가

아래 케이스에 대한 `TEST_F`를 `gilded_rose_test.cpp`에 추가한다.

- 경계값: `sellIn=1`, `sellIn=-1`, `quality=0`, `quality=50`, `quality=2/3/1` (만료 당일)
- 이름 매칭: `"Conjured"` 단독, `"Conjured Item"`, `"Conjured Sword"`, `"conjured"` (NormalUpdater 확인)
- 다중 업데이트: 만료 전후 전환 시 2회 연속 `updateQuality()`

#### 5-4. 완료 조건

- [ ] `docs/phase-5-design.md` 작성 (규칙 표 + 이름 매칭 표 + 테스트 케이스 목록)
- [ ] 누락 테스트 추가 — 모든 신규 테스트 GREEN
- [ ] `gilded_rose.cpp` 변경 없음 (구현 동결)
- [ ] `gilded_rose.h` 변경 없음

---

## 각 Phase 작업 프로세스

각 Phase는 아래 순서를 반드시 따른다.

1. **Design 문서 작성** — `docs/phase-N-design.md`에 변경 의도, 범위, Before/After 코드 스케치 작성
2. **사람이 Design 문서 검토** — 승인 후 다음 단계 진행
3. **구현** — Design 문서대로 코드 작성, 빌드 + 테스트 그린 확인
4. **사람이 코드 검토** — 승인 후 다음 Phase로 이동

---

## 진행 체크리스트

### Phase 0 — Golden Master Test
- [x] `docs/phase-0-design.md` 작성
- [x] Design 문서 검토 (사람)
- [x] 구현: golden_master.txt 생성 + GoldenMaster 테스트 추가
- [x] 코드 검토 (사람)

### Phase 1 — 안전망: 단위 테스트 작성
- [x] `docs/phase-1-design.md` 작성
- [x] Design 문서 검토 (사람)
- [x] 구현: 일반/Aged Brie/Sulfuras/Backstage/Conjured(disabled) 테스트 작성
- [x] 코드 검토 (사람)

### Phase 2 — 소규모 리팩토링: 가독성 개선
- [x] `docs/phase-2-design.md` 작성
- [x] Design 문서 검토 (사람)
- [x] 구현: 범위 기반 for / bool 변수 / `quality = 0`
- [x] 코드 검토 (사람)

### Phase 3 — 중규모 리팩토링: 로직 분리
- [x] `docs/phase-3-design.md` 작성
- [x] Design 문서 검토 (사람)
- [x] 구현: quality 헬퍼 + 타입별 정적 함수 추출
- [x] 코드 검토 (사람)

### Phase 4 — 대규모 리팩토링: 다형성 도입 + Conjured 구현
- [x] `docs/phase-4-design.md` 작성
- [x] Design 문서 검토 (사람)
- [x] 구현: ItemUpdater 전략 패턴 + ConjuredUpdater + 테스트 활성화
- [x] 코드 검토 (사람)

### Phase 5 — Conjured 테스트 보강 및 동작 문서화
- [x] `docs/phase-5-design.md` 작성
- [x] Design 문서 검토 (사람)
- [x] 구현: 누락 테스트 추가 (구현 코드 변경 없음)
- [x] 코드 검토 (사람)
