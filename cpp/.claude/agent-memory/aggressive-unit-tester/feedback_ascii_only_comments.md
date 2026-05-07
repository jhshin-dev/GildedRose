---
name: ASCII-only comments in test files
description: MSVC with code page 949 cannot parse non-ASCII (Korean) characters in .cpp files -- use only ASCII comments
type: feedback
---

Never write Korean (or any non-ASCII) text as inline comments or string literals in .cpp test files for this project.

**Why:** The build environment uses MSVC with the Windows code page 949. When the Write tool saves a file containing Korean multibyte characters, MSVC misinterprets the byte sequences as C++ tokens and produces cascading parse errors (C3861 "identifier not found", C2059 "syntax error: 'switch'", etc.), breaking every TEST_F macro that follows the offending comment.

**How to apply:** All comments in gilded_rose_test.cpp (and any other .cpp file) must use only printable ASCII characters. If a comment describes a Korean concept, write it in English. The section separator `// ----` pattern and `// Arrange / Act / Assert` labels are fine.
