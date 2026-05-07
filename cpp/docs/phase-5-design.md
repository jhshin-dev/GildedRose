# Phase 5 Design — Conjured 테스트 보강 및 동작 문서화

## 목적

Phase 4에서 `ConjuredUpdater` 구현과 기본 테스트 3건은 완료됐다.
그러나 Conjured 고유의 경계값·이름 매칭 규칙이 테스트로 명시되지 않아
동작의 근거가 코드에만 묻혀 있다.

이 Phase는 **구현 변경 없이** 테스트와 문서만 추가해 두 가지를 달성한다.

1. Conjured의 모든 동작 규칙을 이 문서에 완전히 명문화한다.
2. 명문화된 규칙 각각에 대응하는 `TEST_F`가 `gilded_rose_test.cpp`에 존재하도록 보강한다.

---

## 범위

변경 대상:
- `gilded_rose_test.cpp` — 누락 테스트 추가

변경하지 않는 파일:
- `gilded_rose.cpp` — 구현 동결
- `gilded_rose.h`
- `main.cpp`

---

## Conjured 동작 명세

### 기본 규칙

Conjured 아이템은 일반 아이템의 **2배 속도**로 quality가 감소한다.

| 국면 | quality 변화 | sellIn 변화 |
|---|---|---|
| sellIn > 0 (만료 전) | −2 | −1 |
| sellIn = 0 (만료 당일 업데이트) | −2 (sellIn 감소 전) + −2 (만료 후 추가) = −4 합계 | −1 → −1 |
| sellIn < 0 (이미 만료) | −4 합계 | −1 |

> `updateQuality()` 호출 시점의 sellIn 값으로 만료 여부를 판정한다.
> `sellIn = 0`인 아이템을 업데이트하면 sellIn이 −1이 되고 quality는 4 감소한다.

### quality 경계

- quality는 절대 0 미만이 될 수 없다 (`clampQuality` 적용).
- quality 상한(50)은 Conjured에도 적용된다 — 단, 감소 방향이므로 상한 초과는 발생하지 않는다.
  quality = 50에서 시작하는 아이템은 정상적으로 2 또는 4 감소한다.

### 경계값 표

| 입력 (sellIn, quality) | 기대 quality | 비고 |
|---|---|---|
| 10, 20 | 18 | 평상시 −2 |
| 1, 10 | 8 | 만료 전 마지막 날 −2 |
| 0, 10 | 6 | 만료 당일 −4 |
| −1, 10 | 6 | 이미 만료 −4 |
| 5, 1 | 0 | 음수 방지: 1−2 → clamp 0 |
| 0, 1 | 0 | 음수 방지: 만료 당일 clamp 0 |
| 0, 2 | 0 | 음수 방지: 2−2=0, 0−2 → clamp 0 |
| 0, 3 | 0 | 음수 방지: 3−2=1, 1−2 → clamp 0 |
| 5, 0 | 0 | quality 0 유지 |
| 0, 0 | 0 | quality 0 유지 (만료 당일) |
| 5, 50 | 48 | 최대값에서 정상 감소 |

---

## 이름 매칭 명세

`getUpdater()`는 `name.rfind("Conjured", 0) == 0` 으로 Conjured 여부를 판별한다.
이는 **대소문자를 구분하는 prefix 일치**다.

| 아이템 이름 | 판별 결과 | 이유 |
|---|---|---|
| `"Conjured Mana Cake"` | ConjuredUpdater | prefix 일치 |
| `"Conjured Item"` | ConjuredUpdater | prefix 일치 |
| `"Conjured Sword"` | ConjuredUpdater | prefix 일치 |
| `"Conjured"` (이름 자체) | ConjuredUpdater | 전체가 prefix와 동일 |
| `"conjured mana cake"` | NormalUpdater | 소문자 — 대소문자 구분 |
| `"Not Conjured"` | NormalUpdater | prefix 불일치 |
| `"ConjuredItem"` (공백 없음) | ConjuredUpdater | prefix 일치 |

---

## 테스트 케이스 목록

네이밍 규칙: `TEST_F(GildedRoseTest, Conjured_<Scenario>)`

### 기존 테스트 (Phase 1 → Phase 4에서 작성됨)

| 테스트명 | 입력 (sellIn, quality) | 기대 quality | 상태 |
|---|---|---|---|
| `Conjured_QualityDecreasesBy2` | 5, 10 | 8 | 존재 |
| `Conjured_QualityDegradesTwiceAsFastAfterSellDate` | 0, 10 | 6 | 존재 |
| `Conjured_QualityNeverNegative` | 5, 1 | 0 | 존재 |

### Phase 5에서 추가할 테스트

#### 경계값 — sellIn

| 테스트명 | 입력 (sellIn, quality) | 기대 | 검증 항목 |
|---|---|---|---|
| `Conjured_LastDayBeforeSellDate_QualityDecreasesByTwo` | 1, 10 | quality=8 | 만료 전 마지막 날 −2 |
| `Conjured_LastDayBeforeSellDate_SellInBecomesZero` | 1, 10 | sellIn=0 | sellIn 감소 확인 |
| `Conjured_AlreadyPastSellDate_QualityDecreasesByFour` | −1, 20 | quality=16 | 이미 만료 −4 |
| `Conjured_SellInDecreasesBy1` | 5, 10 | sellIn=4 | sellIn 감소 확인 |

#### 경계값 — quality 하한

| 테스트명 | 입력 (sellIn, quality) | 기대 quality | 검증 항목 |
|---|---|---|---|
| `Conjured_Quality0_NeverGoesNegative` | 5, 0 | 0 | 이미 0 → 유지 |
| `Conjured_Quality0OnSellDate_NeverGoesNegative` | 0, 0 | 0 | 만료 당일 0 → 유지 |
| `Conjured_Quality1OnSellDate_ClampedToZero` | 0, 1 | 0 | 만료 당일 clamp |
| `Conjured_Quality2OnSellDate_DecreasesToZero` | 0, 2 | 0 | 2−2=0, 0−2 → clamp |
| `Conjured_Quality3OnSellDate_ClampedToZero` | 0, 3 | 0 | 3−2=1, 1−2 → clamp |

#### 경계값 — quality 상한

| 테스트명 | 입력 (sellIn, quality) | 기대 quality | 검증 항목 |
|---|---|---|---|
| `Conjured_Quality50_DecreasesNormally` | 5, 50 | 48 | 최대값에서 −2 정상 감소 |

#### 이름 매칭

| 테스트명 | 아이템 이름 | 기대 quality | 검증 항목 |
|---|---|---|---|
| `Conjured_PrefixMatch_ConjuredItem` | `"Conjured Item"` | 8 | prefix 일치 |
| `Conjured_PrefixMatch_ConjuredSword` | `"Conjured Sword"` | 8 | prefix 일치 |
| `Conjured_ExactName_TreatedAsConjured` | `"Conjured"` | 8 | 이름 자체가 prefix |
| `Conjured_LowercaseName_TreatedAsNormalItem` | `"conjured mana cake"` | 9 | 소문자 → NormalUpdater |

#### 다중 업데이트

| 테스트명 | 시나리오 | 검증 항목 |
|---|---|---|
| `Conjured_MultiUpdate_TransitionAcrossSellDate` | sellIn=1→0→−1, quality=10→8→4 | 만료 전/후 전환 시 감소율 변화 |

---

## 완료 조건

- [ ] `docs/phase-5-design.md` 작성 (이 문서)
- [ ] Design 문서 검토 (사람)
- [ ] 위 "추가할 테스트" 목록의 모든 `TEST_F` 작성
- [ ] `Conjured_Quality50_DecreasesNormally` 포함 전체 신규 테스트 GREEN
- [ ] 기존 77개 테스트 모두 GREEN 유지
- [ ] `gilded_rose.cpp` / `gilded_rose.h` 변경 없음
