# Phase 3 Design — Medium Refactoring: Logic Separation

## 목적

`updateQuality()`의 아이템 타입별 업데이트 로직을 독립 함수로 분리한다.
현재는 하나의 함수 안에서 타입 판별과 업데이트 로직이 뒤섞여 있어,
어떤 규칙이 어디에 구현됐는지 추적하기 어렵다.

---

## 범위

변경 대상:
- `gilded_rose.cpp` — 정적 헬퍼 함수 추가, `updateQuality()` 구조 개선

변경하지 않는 파일:
- `gilded_rose.h`, `gilded_rose_test.cpp`, `main.cpp`

---

## 변경 항목

### 3-1. quality 경계 헬퍼 함수

quality 증감 시 0~50 범위를 매번 `if`로 검사하는 코드를 헬퍼로 통일한다.

```cpp
static int clampQuality(int quality)
{
    if (quality < 0)  return 0;
    if (quality > 50) return 50;
    return quality;
}
```

### 3-2. 아이템 타입별 정적 함수 추출

각 타입의 업데이트 로직을 `GildedRose` 파일 내 정적 함수로 분리한다.
`updateQuality()`는 타입 판별과 디스패치만 담당한다.

```cpp
static void updateNormal(Item& item);
static void updateAgedBrie(Item& item);
static void updateSulfuras(Item& item);      // no-op
static void updateBackstagePass(Item& item);
```

---

## Before / After

### Before (`updateQuality()` 전체)

```cpp
void GildedRose::updateQuality()
{
    for (auto& item : items)
    {
        const bool isAgedBrie      = item.name == "Aged Brie";
        const bool isBackstagePass = item.name == "Backstage passes to a TAFKAL80ETC concert";
        const bool isSulfuras      = item.name == "Sulfuras, Hand of Ragnaros";

        if (!isAgedBrie && !isBackstagePass)
        {
            if (item.quality > 0)
            {
                if (!isSulfuras)
                {
                    item.quality = item.quality - 1;
                }
            }
        }
        else
        {
            if (item.quality < 50)
            {
                item.quality = item.quality + 1;
                if (isBackstagePass)
                {
                    if (item.sellIn < 11)
                    {
                        if (item.quality < 50) item.quality = item.quality + 1;
                    }
                    if (item.sellIn < 6)
                    {
                        if (item.quality < 50) item.quality = item.quality + 1;
                    }
                }
            }
        }

        if (!isSulfuras)
            item.sellIn = item.sellIn - 1;

        if (item.sellIn < 0)
        {
            if (!isAgedBrie)
            {
                if (!isBackstagePass)
                {
                    if (item.quality > 0)
                        if (!isSulfuras)
                            item.quality = item.quality - 1;
                }
                else
                {
                    item.quality = 0;
                }
            }
            else
            {
                if (item.quality < 50)
                    item.quality = item.quality + 1;
            }
        }
    }
}
```

### After

```cpp
static int clampQuality(int quality)
{
    if (quality < 0)  return 0;
    if (quality > 50) return 50;
    return quality;
}

static void updateNormal(Item& item)
{
    item.quality = clampQuality(item.quality - 1);
    item.sellIn--;
    if (item.sellIn < 0)
        item.quality = clampQuality(item.quality - 1);
}

static void updateAgedBrie(Item& item)
{
    item.quality = clampQuality(item.quality + 1);
    item.sellIn--;
    if (item.sellIn < 0)
        item.quality = clampQuality(item.quality + 1);
}

static void updateSulfuras(Item& /*item*/)
{
    // sellIn과 quality 변화 없음
}

static void updateBackstagePass(Item& item)
{
    item.quality = clampQuality(item.quality + 1);
    if (item.sellIn <= 10)
        item.quality = clampQuality(item.quality + 1);
    if (item.sellIn <= 5)
        item.quality = clampQuality(item.quality + 1);

    item.sellIn--;

    if (item.sellIn < 0)
        item.quality = 0;
}

void GildedRose::updateQuality()
{
    for (auto& item : items)
    {
        if      (item.name == "Aged Brie")                                      updateAgedBrie(item);
        else if (item.name == "Sulfuras, Hand of Ragnaros")                     updateSulfuras(item);
        else if (item.name == "Backstage passes to a TAFKAL80ETC concert")      updateBackstagePass(item);
        else                                                                    updateNormal(item);
    }
}
```

---

## 주의

- `updateBackstagePass`의 `sellIn <= 10` / `sellIn <= 5` 경계는
  현재 코드의 `sellIn < 11` / `sellIn < 6`과 동일하다.
  sellIn 감소 전 기준이므로 조건을 바꾸지 않는다.
- `clampQuality`는 Sulfuras(quality=80)에는 적용하지 않는다.
  `updateSulfuras`가 아무것도 하지 않으므로 자연히 제외된다.

---

## 완료 조건

- [ ] `clampQuality` 헬퍼 추가
- [ ] `updateNormal` / `updateAgedBrie` / `updateSulfuras` / `updateBackstagePass` 추출
- [ ] `updateQuality()` 를 디스패치 전용으로 단순화
- [ ] 빌드 성공
- [ ] 23/23 테스트 GREEN (GoldenMaster 포함)
