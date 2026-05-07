# Phase 1 Design — Unit Tests (Safety Net)

## 목적

현재 `gilded_rose.cpp`의 동작을 아이템 타입별·경계값별로 단위 테스트로 고정한다.
Golden Master(Phase 0)는 전체 출력을 통째로 비교하므로 어디서 깨졌는지 알 수 없다.
단위 테스트는 **어떤 규칙이 깨졌는지** 즉시 가리키는 두 번째 안전망이다.

---

## 범위

변경 대상:
- `gilded_rose_test.cpp` — 픽스처 및 테스트 케이스 추가

변경하지 않는 파일:
- `gilded_rose.cpp`, `gilded_rose.h`, `main.cpp`

---

## 테스트 픽스처

매 테스트마다 반복되는 `vector<Item>` 생성 → `GildedRose` 생성 → `updateQuality()` 호출을
픽스처 헬퍼로 추출한다.

```cpp
class GildedRoseTest : public ::testing::Test {
protected:
    Item updateOnce(const std::string& name, int sellIn, int quality) {
        std::vector<Item> items = { { name, sellIn, quality } };
        GildedRose app(items);
        app.updateQuality();
        return items[0];
    }
};
```

기존 `TEST(GildedRoseTest, ...)` → `TEST_F(GildedRoseTest, ...)` 로 전환한다.
`GoldenMaster`처럼 아이템이 여러 개 필요한 테스트는 픽스처 내에서 직접 구성한다.

---

## 테스트 케이스 목록

네이밍 규칙: `TEST_F(GildedRoseTest, <ItemType>_<Scenario>)`

### 1. Normal Item

| 테스트명 | 입력 (sellIn, quality) | 기대 |
|---|---|---|
| `NormalItem_QualityDecreasesBy1` | 10, 20 | quality=19 |
| `NormalItem_SellInDecreasesBy1` | 10, 20 | sellIn=9 |
| `NormalItem_QualityDegradesTwiceAfterSellDate` | 0, 20 | quality=18 |
| `NormalItem_QualityNeverNegative` | 5, 0 | quality=0 |
| `NormalItem_QualityNeverNegativeAfterSellDate` | 0, 0 | quality=0 |

### 2. Aged Brie

| 테스트명 | 입력 (sellIn, quality) | 기대 quality |
|---|---|---|
| `AgedBrie_QualityIncreasesBy1` | 5, 10 | 11 |
| `AgedBrie_QualityIncreasesTwiceAfterSellDate` | 0, 10 | 12 |
| `AgedBrie_QualityMaxes50` | 5, 50 | 50 |
| `AgedBrie_QualityDoesNotExceed50AfterSellDate` | 0, 49 | 50 |

### 3. Sulfuras

| 테스트명 | 입력 (sellIn, quality) | 기대 |
|---|---|---|
| `Sulfuras_SellInUnchanged` | 5, 80 | sellIn=5 |
| `Sulfuras_QualityUnchanged` | 5, 80 | quality=80 |

### 4. Backstage Passes

| 테스트명 | 입력 (sellIn, quality) | 기대 quality |
|---|---|---|
| `BackstagePass_QualityIncreasesBy1_MoreThan10Days` | 15, 20 | 21 |
| `BackstagePass_QualityIncreasesBy1_Exactly11Days` | 11, 20 | 21 |  ← 경계
| `BackstagePass_QualityIncreasesBy2_Exactly10Days` | 10, 20 | 22 |  ← 경계
| `BackstagePass_QualityIncreasesBy2_Between6And10Days` | 7, 20 | 22 |
| `BackstagePass_QualityIncreasesBy2_Exactly6Days` | 6, 20 | 22 |   ← 경계
| `BackstagePass_QualityIncreasesBy3_Exactly5Days` | 5, 20 | 23 |   ← 경계
| `BackstagePass_QualityIncreasesBy3_Between1And5Days` | 3, 20 | 23 |
| `BackstagePass_QualityDropsTo0_AfterConcert` | 0, 20 | 0 |
| `BackstagePass_QualityMaxes50_In10DayRange` | 8, 49 | 50 |
| `BackstagePass_QualityMaxes50_In5DayRange` | 3, 49 | 50 |

### 5. Conjured (비활성 — Phase 4에서 활성화)

`DISABLED_` 접두어로 작성하여 현재는 실행되지 않게 한다.

| 테스트명 | 입력 (sellIn, quality) | 기대 quality |
|---|---|---|
| `DISABLED_Conjured_QualityDecreasesBy2` | 5, 10 | 8 |
| `DISABLED_Conjured_QualityDegradesTwiceAsFastAfterSellDate` | 0, 10 | 6 |
| `DISABLED_Conjured_QualityNeverNegative` | 5, 1 | 0 |

---

## 완료 조건

- [ ] 픽스처(`GildedRoseTest`) 및 `updateOnce()` 헬퍼 추가
- [ ] 기존 `Foo`, `GoldenMaster` 테스트를 `TEST_F`로 전환
- [ ] 위 테스트 케이스 전부 작성
- [ ] `DISABLED_` 테스트 제외 전체 GREEN
