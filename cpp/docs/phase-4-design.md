# Phase 4 Design — Large Refactoring: Strategy Pattern + Conjured

## 목적

새로운 아이템 타입을 추가할 때 기존 코드를 수정하지 않도록
전략 패턴(Strategy Pattern)을 도입한다.
현재 if-else 디스패치 체인은 타입이 늘어날수록 함께 늘어나야 한다.

이와 함께 Conjured 아이템을 구현하고, Phase 1에서 예약한 `DISABLED_` 테스트를 활성화한다.

---

## 범위

변경 대상:
- `gilded_rose.cpp` — `ItemUpdater` 인터페이스 + 구현체 + 팩토리 도입

변경하지 않는 파일:
- `gilded_rose.h` (`Item`, `GildedRose` 외부 인터페이스 불변)
- `main.cpp`

변경 대상 (테스트):
- `gilded_rose_test.cpp` — `DISABLED_Conjured_*` 접두어 제거

---

## 설계

### 4-1. `ItemUpdater` 인터페이스

`gilded_rose.cpp` 내부에만 정의한다 (헤더 노출 불필요).

```cpp
struct ItemUpdater {
    virtual void update(Item& item) const = 0;
    virtual ~ItemUpdater() = default;
};
```

### 4-2. 타입별 구현체

Phase 3의 정적 함수 로직을 각 구현체의 `update()`로 이전한다.
`clampQuality()`는 그대로 유지한다.

```cpp
struct NormalUpdater : ItemUpdater {
    void update(Item& item) const override {
        item.quality = clampQuality(item.quality - 1);
        item.sellIn--;
        if (item.sellIn < 0)
            item.quality = clampQuality(item.quality - 1);
    }
};

struct AgedBrieUpdater : ItemUpdater {
    void update(Item& item) const override {
        item.quality = clampQuality(item.quality + 1);
        item.sellIn--;
        if (item.sellIn < 0)
            item.quality = clampQuality(item.quality + 1);
    }
};

struct SulfurasUpdater : ItemUpdater {
    void update(Item& /*item*/) const override {}
};

struct BackstagePassUpdater : ItemUpdater {
    void update(Item& item) const override {
        item.quality = clampQuality(item.quality + 1);
        if (item.sellIn <= 10)
            item.quality = clampQuality(item.quality + 1);
        if (item.sellIn <= 5)
            item.quality = clampQuality(item.quality + 1);
        item.sellIn--;
        if (item.sellIn < 0)
            item.quality = 0;
    }
};

struct ConjuredUpdater : ItemUpdater {
    void update(Item& item) const override {
        item.quality = clampQuality(item.quality - 2);
        item.sellIn--;
        if (item.sellIn < 0)
            item.quality = clampQuality(item.quality - 2);
    }
};
```

### 4-3. 팩토리 함수

각 구현체를 `static` 인스턴스로 보관하고, 이름으로 선택해 반환한다.
Conjured는 이름이 `"Conjured"`로 시작하는 모든 아이템에 적용한다.

```cpp
static const ItemUpdater& getUpdater(const std::string& name)
{
    static const NormalUpdater        normal;
    static const AgedBrieUpdater      agedBrie;
    static const SulfurasUpdater      sulfuras;
    static const BackstagePassUpdater backstagePass;
    static const ConjuredUpdater      conjured;

    if (name == "Aged Brie")                                    return agedBrie;
    if (name == "Sulfuras, Hand of Ragnaros")                   return sulfuras;
    if (name == "Backstage passes to a TAFKAL80ETC concert")    return backstagePass;
    if (name.rfind("Conjured", 0) == 0)                         return conjured;
    return normal;
}
```

### 4-4. `updateQuality()` 단순화

```cpp
void GildedRose::updateQuality()
{
    for (auto& item : items)
        getUpdater(item.name).update(item);
}
```

### 4-5. Conjured 테스트 활성화

`gilded_rose_test.cpp`에서 `DISABLED_` 접두어를 제거한다.

```
DISABLED_Conjured_QualityDecreasesBy2              → Conjured_QualityDecreasesBy2
DISABLED_Conjured_QualityDegradesTwiceAsFast...    → Conjured_QualityDegradesTwiceAsFast...
DISABLED_Conjured_QualityNeverNegative             → Conjured_QualityNeverNegative
```

---

## Conjured 규칙

| 케이스 | 입력 (sellIn, quality) | 기대 quality |
|---|---|---|
| 평상시 2배 하락 | 5, 10 | 8 |
| 만료 후 4배 하락 | 0, 10 | 6 |
| quality 0 미만 방지 | 5, 1 | 0 |

---

## 완료 조건

- [ ] `ItemUpdater` 인터페이스 및 5개 구현체 작성
- [ ] `getUpdater()` 팩토리 함수 작성
- [ ] `updateQuality()` 단순화
- [ ] Phase 3의 정적 함수(`updateNormal` 등) 제거
- [ ] Conjured 테스트 `DISABLED_` 접두어 제거
- [ ] 빌드 성공
- [ ] **26/26** 테스트 GREEN (GoldenMaster 포함)
