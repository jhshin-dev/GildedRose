# Memory Index

<!-- Add memory entries below as: - [Title](file.md) — one-line hook -->
- [Conjured implementation status](project_conjured_impl_status.md) — CLAUDE.md line 56 still says "(미구현)" but ConjuredUpdater is fully implemented since Phase 4
- [CLAUDE.md phase doc list gap](project_phase_doc_list_in_claude_md.md) — CLAUDE.md lists design docs for N=1–4 only; Phase 0 and Phase 5 docs are omitted from that index line
- [sellIn=0 boundary confirmed](reference_sellin0_boundary.md) — sellIn=0 at call time means "expiring this call"; condition `sellIn < 0` fires after sellIn-- so input-0 triggers double-delta
