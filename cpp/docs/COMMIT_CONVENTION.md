# Commit Convention

## 언어

- 커밋 메시지 전체(subject, body, footer)는 **영어**로 작성한다.

## 형식

```
[type] subject

body

footer
```

- 헤더는 `[type]` 형식으로 대괄호를 사용한다.

---

## Type

| type | 설명 |
|---|---|
| `feat` | 새 기능 추가 |
| `fix` | 버그 수정 |
| `refactor` | 동작 변경 없이 코드 구조 개선 |
| `test` | 테스트 추가 또는 수정 |
| `docs` | 문서 작성 또는 수정 |
| `chore` | 빌드 설정, 패키지, 기타 잡무 |

## Subject

- 명령형 현재형으로 작성한다 (Add, Fix, Extract — not Added, Fixes)
- 첫 글자 대문자
- 마침표 없음
- 50자 이내

## Body (선택)

- 한 줄 72자 이내
- **무엇을** 바꿨는지보다 **왜** 바꿨는지를 설명한다
- subject와 빈 줄 한 줄로 구분

## Footer (선택)

- `Co-Authored-By:` — 공동 작성자 표기
- `Refs:` — 관련 이슈 또는 문서 참조

---

## 예시

```
[fix] Emergency fix for quality going below zero
```

```
[docs] Add refactoring plan and phase workflow

Add docs/PLAN.md with 4-phase refactoring plan and checklists.
Record phase workflow (design → review → implement → review) in CLAUDE.md.
```

```
[test] Add unit tests for all item types as safety net

Cover Normal / Aged Brie / Sulfuras / Backstage passes including boundary values.
Reserve Conjured tests with DISABLED_ prefix until Phase 4.
```

```
[refactor] Replace index loop with range-based for
```
