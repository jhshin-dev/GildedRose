# Phase 0 Design — Golden Master Test

## 목적

리팩토링 전 현재 시스템의 출력을 스냅샷으로 고정한다.

단위 테스트(Phase 1)는 의도한 동작을 검증하지만, 작성자가 잘못 이해한 규칙은 걸러내지 못한다.
Golden Master는 현재 코드가 실제로 내보내는 출력을 그대로 기록하여,
**의도하지 않은 동작 변경**을 빌드 수준에서 감지하는 회귀 방지망이다.

---

## 범위

- Release 빌드의 `main()` 30일 시뮬레이션 출력을 파일로 캡처한다.
- 해당 출력을 `golden_master.txt`로 저장한다.
- Debug 빌드 테스트에 Golden Master 비교 테스트를 추가한다.

변경 대상 파일:
- `docs/golden_master.txt` (신규 — 기준 출력 스냅샷)
- `gilded_rose_test.cpp` (신규 테스트 1건 추가)

변경하지 않는 파일:
- `gilded_rose.cpp`, `gilded_rose.h`, `main.cpp`

---

## 절차

### Step 1 — Release 빌드 후 출력 캡처

```
MSBuild GildedRose.sln -p:Configuration=Release -p:Platform=x64
x64\Release\GildedRose.exe > docs\golden_master.txt
```

### Step 2 — Golden Master 비교 테스트 추가

`gilded_rose_test.cpp`에 아래 테스트를 추가한다.

```cpp
TEST(GildedRoseTest, GoldenMaster) {
    // Arrange — main()의 초기 아이템 목록과 동일하게 구성
    std::vector<Item> items = {
        { "+5 Dexterity Vest",                              10, 20 },
        { "Aged Brie",                                       2,  0 },
        { "Elixir of the Mongoose",                          5,  7 },
        { "Sulfuras, Hand of Ragnaros",                      0, 80 },
        { "Sulfuras, Hand of Ragnaros",                     -1, 80 },
        { "Backstage passes to a TAFKAL80ETC concert",      15, 20 },
        { "Backstage passes to a TAFKAL80ETC concert",      10, 49 },
        { "Backstage passes to a TAFKAL80ETC concert",       5, 49 },
    };
    GildedRose app(items);

    // Act — 30일 시뮬레이션, 출력을 문자열로 캡처
    std::ostringstream oss;
    for (int day = 0; day <= 30; day++) {
        oss << "-------- day " << day << " --------\n";
        oss << "name, sellIn, quality\n";
        for (const auto& item : items)
            oss << item.name << ", " << item.sellIn << ", " << item.quality << "\n";
        oss << "\n";
        app.updateQuality();
    }

    // Assert — golden_master.txt와 완전 일치
    std::ifstream f("golden_master.txt");
    std::string expected((std::istreambuf_iterator<char>(f)),
                          std::istreambuf_iterator<char>());
    EXPECT_EQ(expected, oss.str());
}
```

---

## 완료 조건

- [ ] `docs/golden_master.txt` 생성
- [ ] `GoldenMaster` 테스트 추가
- [ ] Debug 빌드 후 `GoldenMaster` 테스트 GREEN

---

## 주의

- `golden_master.txt`는 현재 코드의 **있는 그대로의 출력**을 담는다. 버그가 있어도 그대로 기록한다.
- Phase 4 완료 후, Conjured 아이템이 추가되면 golden_master.txt를 갱신한다.
- 줄바꿈 문자(`\n` vs `\r\n`)가 플랫폼에 따라 달라질 수 있으므로 `golden_master.txt`를 `.gitattributes`로 LF 고정한다.
