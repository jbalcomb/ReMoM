# Nuked-OPL3-fast — provenance and vetting record

Per [doc/@Devel/Dependency-Vetting.md](../../doc/@Devel/Dependency-Vetting.md). No trust score, by design.

**Use:** the OPL3 (YMF262) chip emulator for the AIL 2.14 port ([PLAN-AIL-Port.md](../../doc/@AI_Plans/PLAN-AIL-Port.md)).
**Tier:** A, because it ships to users.
**Decision:** use it. Made by the maintainer (Jim Balcomb) on 2026-11-29.

## Pin

| Item | Value |
|---|---|
| Source | `https://github.com/tgies/Nuked-OPL3-fast`, tag `v1.8-fast.3` |
| Commit | `5d30ee94ba538cc7bb950c937725c20eb7819567` (2026-07-11) |
| Based on | upstream `nukeykt/Nuked-OPL3` commit `cfedb09` (2024-07-01, "v1.8") |
| Licence | LGPL-2.1-or-later (from `LICENSE` and the `opl3.c` header) |

Vendored files, unmodified, with SHA256:

```
76a03fc48642f0cccd252dd7cae5756da152a64c5964dc1355384dff612262a3  opl3.c
5bf1d66da9ffc2a5cb7bc825900eeb667443cbf2676eb285075a5d6051a5da90  opl3.h
ecdb88b8fcb090069deb8eb8ef9279e3cda81c3d0f5362b12f61c60590e85f66  wf_rom.h
7ffe1954587c77dfba1cf8eb9b2ea743671fa6e63f9e7a2f258119d42e14eefe  LICENSE
10c9d55c710eacd0b3b57bb7626f37a0ac239db4d2bfd8b6f6c8fced5d1c3ea8  README.md
3fc260cc43c6bb24ab2966795eff3d71261e80c004772e4f56b19052bb308d7a  gen_logsin.py
```

Re-vet whenever the pin changes.

## Facts checked (2026-11-29)

- The fork was created 2026-05-09. Its last push was 2026-08-18, and it has three releases (fast.1 to fast.3).
- Every fork commit after upstream `cfedb09` is by Tony Gies: 18 commits, 2026-05-13 to 2026-07-12.
- Upstream (`nukeykt/Nuked-OPL3`, 255 stars, LGPL-2.1) has one commit by Tony Gies, dated 2026-07-17. Its issue tracker has two issues opened by `tgies`: #36 "FYI: Nuked-OPL3-fast" and #38 "fix 4-op channel frequency latching".
- The fork's README says the optimizations were offered upstream and declined.
- It is source only, with no binaries. We build it from these files, so the shipped object comes from the reviewed source.
- **Runtime behaviour:** `opl3.c`, `opl3.h` and `wf_rom.h` make no file, network, process, environment or heap calls. Their only includes are `stddef.h`, `stdio.h`, `stdlib.h`, `string.h`, `math.h`, `inttypes.h` and `stdint.h`.

## Flags (from `tools/vet_dependency.py`)

- The distribution repository is young, 0.6 years old.
- Upstream tenure is short (0.4 years, one commit), and the fork published releases before its author's first upstream commit.
- Upstream does not endorse the fork. The FYI issue is the fork author's own notice, not an upstream link.

These are weighed against the fact that it is about 2200 lines of reviewable, side-effect-free C, vendored at a pinned hash.

## Gaps (not checked)

- The fork claims bit-exact output against upstream `cfedb09`, but its test suite is not published, so the claim is unverified here. We can close this gap by rendering the same register log through upstream `cfedb09` and through this fork, then comparing the output.
- Account or key compromise of `tgies`: not checkable, and partly mitigated because we vendor at a pinned hash and do not track the repository.
- Sanctions screening: not applicable to an individual contributor in an honest reading, so it was not screened.
- A line-by-line review of the performance changes against upstream was not done.

## Licence fit

ReMoM is GPLv3 (`LICENSE.md`, added in `822975cd`, 2026-10-25). LGPL-2.1-or-later code may be combined into a GPLv3 program, statically linked or not. The BRA's "no root licence file" concern (BRA-Native-Win32-Audio §7) is out of date.
