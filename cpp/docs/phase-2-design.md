# Phase 2 Design — Small Refactoring: Readability

## 목적

동작을 변경하지 않고 `updateQuality()` 내부의 가독성을 개선한다.
각 변경은 독립적으로 테스트를 통과해야 한다.

---

## 범위

변경 대상:
- `gilded_rose.cpp` — `updateQuality()` 내부만 수정

변경하지 않는 파일:
- `gilded_rose.h`, `gilded_rose_test.cpp`, `main.cpp`

---

## 변경 항목

### 2-1. 인덱스 기반 루프 → 범위 기반 for

`items[i]`를 반복 접근하는 구조를 `auto& item` 참조로 교체한다.

**Before**
```cpp
for (int i = 0; i < items.size(); i++)
{
    if (items[i].name != "Aged Brie" && ...)
    {
        if (items[i].quality > 0)
        {
            if (items[i].name != "Sulfuras, Hand of Ragnaros")
            {
                items[i].quality = items[i].quality - 1;
            }
        }
    }
    ...
}
```

**After**
```cpp
for (auto& item : items)
{
    if (item.name != "Aged Brie" && ...)
    {
        if (item.quality > 0)
        {
            if (item.name != "Sulfuras, Hand of Ragnaros")
            {
                item.quality = item.quality - 1;
            }
        }
    }
    ...
}
```

---

### 2-2. 매직 스트링 → 이름 있는 bool 지역 변수

문자열 리터럴 직접 비교를 루프 상단의 bool 변수로 대체한다.
조건 분기의 의도가 명확해진다.

**Before**
```cpp
if (items[i].name != "Aged Brie" && items[i].name != "Backstage passes to a TAFKAL80ETC concert")
{
    ...
    if (items[i].name != "Sulfuras, Hand of Ragnaros")
    ...
}
else
{
    ...
    if (items[i].name == "Backstage passes to a TAFKAL80ETC concert")
    ...
}
```

**After**
```cpp
for (auto& item : items)
{
    const bool isAgedBrie      = item.name == "Aged Brie";
    const bool isBackstagePass = item.name == "Backstage passes to a TAFKAL80ETC concert";
    const bool isSulfuras      = item.name == "Sulfuras, Hand of Ragnaros";

    if (!isAgedBrie && !isBackstagePass)
    {
        ...
        if (!isSulfuras)
        ...
    }
    else
    {
        ...
        if (isBackstagePass)
        ...
    }
}
```

---

### 2-3. `quality = quality - quality` → `quality = 0`

공연 이후 Backstage pass의 quality를 0으로 만드는 코드.
현재 표현은 의도를 숨긴다.

**Before**
```cpp
items[i].quality = items[i].quality - items[i].quality;
```

**After**
```cpp
item.quality = 0;
```

---

## 적용 순서

세 변경을 한 번에 적용한다. 모두 동일 함수 내 표현 변경이므로
분리 커밋보다 하나의 커밋으로 묶는 것이 이력 추적에 유리하다.

---

## 완료 조건

- [ ] `updateQuality()` 내부에 2-1, 2-2, 2-3 모두 적용
- [ ] 빌드 성공
- [ ] 23/23 테스트 GREEN (GoldenMaster 포함)
