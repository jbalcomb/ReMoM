# Munt libmt32emu: provenance and vetting record

Per [doc/@Devel/Dependency-Vetting.md](../../doc/@Devel/Dependency-Vetting.md). No trust score, by design.

**Use:** the Roland MT-32 emulator for the AIL port's MT-32 driver (`ail/src/MT32.c`), when ReMoM.ini says `[Audio] sound_card = mt32`.
**Tier:** A, because it ships to users.
**Decision:** pending. The maintainer (Jim Balcomb) decides and records the date here.

## Pin

| Item | Value |
|---|---|
| Source | `https://github.com/munt/munt`, tag `libmt32emu_2_8_6` (an annotated tag) |
| Commit | `91d2205eb8f2591d177b257b92e2c75f830508de` (2026-11-08, "Bumped mt32emu 2.8.6, documented changes (#148)") |
| Vendored | `mt32emu/src/` without `test/`, plus `COPYING.txt`, `COPYING.LESSER.txt`, `AUTHORS.txt`, `README.md`, `NEWS.txt`, `info.txt` |
| Licence | LGPL-2.1-or-later (the header of every source file; `COPYING.LESSER.txt`) |
| Ours | `config/config.h`: Munt's `src/config.h.in` filled in by hand for a static build with both APIs, as its CMakeLists.txt would. Nothing else is changed. |

Built from Munt's own source list (`mt32emu/CMakeLists.txt`: the C++ sources, the C interface, the internal resampler) in
[ail/CMakeLists.txt](../../ail/CMakeLists.txt) and [Makefile.am](../../Makefile.am), with `MT32EMU_WITH_INTERNAL_RESAMPLER`.
`SoxrAdapter.cpp` and `SamplerateAdapter.cpp` are vendored but not built.

Vendored files, unmodified, with SHA256:

```
23034dedee24780795f09d98d3a65b204122e06ee84c59d35c82df2bb6156333  AUTHORS.txt
d2efc89fbb7533572a472d34e07964951810a3a4f8d3159ecc2dcaa1452c5c26  COPYING.LESSER.txt
9f2e250993c6206fac643824e05e5a0d7d3e0895d9e09a5ce4b12bc2610afc11  COPYING.txt
0c5a8713c5d75c8be25ecdd82d41ee7622f9da3590d1eb530dba8cd1340201a8  NEWS.txt
d9a0c83f864cd2fe7d054439e7d054bef8664211382ae4e2eb0b17537c0ed2eb  README.md
f7cbdcbcf63b8b2824dca1fc0cea48e29db94d94ccf83a18958a5716f769afd8  info.txt
7a111e6a1fdec0f9a9c2ff1bda0e3159b604b3aa86aab7ff80313b492ffd79df  src/Analog.cpp
4a8bb123986eb75525804b7acc83ce57c46e2bd84394f6ff3a5a9476c307bdd2  src/Analog.h
91469e8bc0e538dc5c5b80388b32bf4a8c7df3c91059059dc3faf08423fa1ade  src/BReverbModel.cpp
578926ac78da24c999da44cb8be0ccfdc6c2355f34f83be5c04aa4c37ad567a4  src/BReverbModel.h
50f1a9b94a53b372910ad610f85369a4176010a3c44cf5d724a5e92ea4129d8c  src/Display.cpp
8f9e4a6f0294a2551c9aec5f34935436cddb66eb2348f0e70f489af5c3ecc30b  src/Display.h
1de85c0ac492c5674996419cc2501b0a19503e221b25beb3560a644b89648ef9  src/Enumerations.h
f6c0ac43404c2dea7d85ea4fafdf0184e4c4f6252e79d60954979c10c1823441  src/File.cpp
faead0e5f039a0a6574820e3e140b4986f783d4bd68508517a89ffa781e606f4  src/File.h
ae2ec9d86e94b9fff6f0a12e5efabd4f6d281396996bb1b4b1eed023673cfea3  src/FileStream.cpp
e033f3cec7b310153faec27b93488cd6b7511364c11c58a42ae342bbdbdbc267  src/FileStream.h
573e2bb4b28ac3eeabddce34624ce6fe0a875c32e51047fd1b26d3e03fe101c9  src/LA32FloatMath.h
e6724c7302762383671d6d4c3c7b7bf882456810940f87fd9e91b1ae36968d03  src/LA32FloatWaveGenerator.cpp
5d3f3b6dcca7cd9aab1f20c75a3cab72f1347f23c1c24b6cf4a40cdaa7d1b8dc  src/LA32FloatWaveGenerator.h
d22b0fad023d9327e70aedc8c98a05b30cb9bbf8fdec484aa8006648baff5eb9  src/LA32Ramp.cpp
fdbe12fe38bd989b08a7c6dbc5745892468e4f0407f0290935dd0bd1e00a390c  src/LA32Ramp.h
9e5f138d3aeccceeaac8049220231e094fa4f8e54d0dc38167b91e8662c219ae  src/LA32WaveGenerator.cpp
560258f1e4b560d08483c1991cd797ae332b1bba373eec04df06b974f4e31eba  src/LA32WaveGenerator.h
2177831369ea30ff975f8a598e561f3884765c95f53f4d08c1cabcdf5db76098  src/MemoryRegion.h
ac39ec84679cc31b218eec4665041e028e3f8ea2c133bdf73d18bb67aa10a168  src/MidiEventQueue.h
9291e880f61bbf2b65a114af790b9f19e5bcf5ed8fa284f348f18b0e28904b77  src/MidiStreamParser.cpp
59428e67a198231c47a8737edfeb2ab83233c371c51545bfac1780d036f7aedc  src/MidiStreamParser.h
c346cf0fc8a5555de035a9b84f4b663b29dfa731f8a544bbd90d26eac43655a5  src/Part.cpp
03d1698ef92a658d274dd92a9616c53df9d9a6172479e916118d3573baf77f97  src/Part.h
557505b42bbcc995dccc08307a2651aad35758eb91e1dfb153fb29787b644ed4  src/Partial.cpp
30bbfadf878b7e0344bc71f3779db22c7e701d89ae5fb5370294a7871dacc20a  src/Partial.h
cc2bbab2e42bf6d2a4b956f14e80aea107dce54cae58038594835ba1a38935e2  src/PartialManager.cpp
60495ef21f80d9b19670204534f83abd31ff612c12e7af109312336587276659  src/PartialManager.h
d4d284ae7c12ba96367cc7d9fac58a00476ba6e00e1add22eb77d0d3beddb447  src/Poly.cpp
74097ee3c36ba5e765ad8ee8cb366f5285b7d255b0acb50cd4e61f5c23182ec5  src/Poly.h
9d32f76bf68afffe83c1595344bdbf36cad994c3798693492b0b70c4e0d50495  src/ROMInfo.cpp
a768d42f3ef93f0724029c5e969ef8e0a7fdb0837cea9d4b1a3f48d4af639242  src/ROMInfo.h
b602e52a3322c9f2ebcdccdbb52cb8fdc4315d677ffc24e5d67aa677c4f5dcfd  src/SampleRateConverter.cpp
85957e44ddb66752ca7abb610a9279d9bb763fa6c5aa1285ab3622ab0af717ac  src/SampleRateConverter.h
ff4251e2d22dda9cbcd1e65bcac1c3bfdd0bd43f5e19bf4256633eca30485a4e  src/Structures.h
b49dc461ee73852203e7bcdf3c977ca4bb84cbf13f296dc17c5c10944a0b302c  src/Synth.cpp
cd212f66fef72a1401993049bf956b55805f6a56e6fdf01c1441d0340461d014  src/Synth.h
d22d21ced14f31b407b3c81a3cee45f6b9938ee092316db7b6e499b6c274e5ca  src/SysexBuilder.h
517a156ea6e8c3f6d905ed50af236381897edb7615880981fa2cfeb8f3d69d01  src/TVA.cpp
e2ada77b320fae70d60d3a915879505f499af44a96b5124d6c126a2573987882  src/TVA.h
7c116c01d90e025e99d5593a4401ff35e19dd4aa7c4cef01b63df981752bc761  src/TVF.cpp
4dec40dd324e0e116c1e9fad36329aae03246c49a371036d733d00553ee9b786  src/TVF.h
35d7c702dd60b93c745757a749edaa8d177cdbbf4ed61caf2a27bc716d1d1c33  src/TVP.cpp
2eef51993c681ef6e91a711ef404c146d8974fa00e443b3f3cf5a0b4ad623de6  src/TVP.h
c25ce6bd64b9a6c3510a0ec0017040e551fdbf8c4785c7526d3e4fd7bcfbbcde  src/Tables.cpp
94decf6264034656cba3083d948a88478413a64e5d083e2e2aa6247c0471264c  src/Tables.h
e08ce7f2fe673706d50be78b02252ef617d8ed59883f86bbeda0532ea0888074  src/Types.h
4512c77bbb08e1d92fd613dfc4294109bd5fa2305d36b044252f4fafcdbf23e7  src/VersionTagging.cpp
f34a984c73eb76d36ebcce94703bb454bf809d909d504046112624a8bc9e8b75  src/VersionTagging.h
dfa92b411409470572a80aac2fec9a592971282a066b4ae016259a4dc0c313e1  src/c_interface/c_interface.cpp
5c464378944988a86e55472eca07da9a048573d2c851833c6af2eb947bd76846  src/c_interface/c_interface.h
280f2911113e983415936bd4579d08c2b4f40bf53843b99adddf11384171eafe  src/c_interface/c_types.h
313798b8c4fa0f888114f8225a07a98948aed174b0d44ccde162f6e922548756  src/c_interface/cpp_interface.h
d990aa51b5aa489125b5631062dd0bff10f1452d49ffadda346088d847557511  src/config.h.in
5fcd3ebe72760bdb417961bbd9df081169a59ddf4a6fc83c13dbd7e82aa310a0  src/globals.h
2b0c3098c9a713ea35505fdaa8cdf676d918e03ebff7ae9665175c510836158d  src/internals.h
8376743b02f4bdcc6ab73b92adff3462b0b50d46850ed423287eef11768d23af  src/mmath.h
6be9499243ea7be55eba850cf8d961a4d10da2663fe3fe28850742f785c9316c  src/mt32emu.h
657fae76490c092fe11e9a7599b8c2b592467214b705f958533061fa42a11fc6  src/mt32emu.pc.in
ff0ba7d32f622650d8ab0bb0578f058fd998ce637f8e77a350467a1064fc8851  src/sha1/sha1.cpp
3b9e6459683e8641148976e1be567ef2dabc6d721173b1a578c213ae48c52497  src/sha1/sha1.h
c34c939091eccfb59c64b019f62a21cb0688864b356909c7cc3be1ca130f2dbc  src/srchelper/InternalResampler.cpp
745d889773c8729f1eedf25dce9ae2e9a1de95f16163af4f2ae6e0ad8f87a730  src/srchelper/InternalResampler.h
b81e6011975ffdb904f3a0aaae4c2050023ada42a19e780053fc043e6284251e  src/srchelper/SamplerateAdapter.cpp
2839b0b7cfc3b073a1e604e711bd013cfce7270b190c7b4a17e4fa95f6c9b913  src/srchelper/SamplerateAdapter.h
1ae858422e63aa4f95f6c68ec2e41961519f011a54857a054be42c6f74321c52  src/srchelper/SoxrAdapter.cpp
9ffdc5bf044fbcf586704878a99e0092fce76af1d5f020eee575ddc38685faa5  src/srchelper/SoxrAdapter.h
425e84e3e952c60704908d4411e00c71d86ae80d6c88b138585c77e1e09653bc  src/srchelper/srctools/include/FIRResampler.h
ff58d229e635bd8ad07e49616a73915596b5824b55f59b9bff28d1e5393db177  src/srchelper/srctools/include/FloatSampleProvider.h
03955a5fda6575d55c2291aab911e117b86d8cdb1fea007e6d2527ba9f1dfadb  src/srchelper/srctools/include/IIR2xResampler.h
4dae5182d0d0a46cd7c69fb5ec0bfcc7810e2efbda4139f451cc08756c8917d7  src/srchelper/srctools/include/LinearResampler.h
5811d0595d53103f3728169aa40c1927d0439d5d480e25c36ee436c192c1e5db  src/srchelper/srctools/include/ResamplerModel.h
43c348b1687fb8f989c9382cab1d9552d91660fdcffca732048efe738b363086  src/srchelper/srctools/include/ResamplerStage.h
dc7bc727133ac2d800893e6c91158e580e1de32cb988a795d187ecfd4bf6497c  src/srchelper/srctools/include/SincResampler.h
6c03bd9328ecc7d989a4df451adc9774154ffe11dc44818cc8d624580cd1cd88  src/srchelper/srctools/src/FIRResampler.cpp
ff5f8e5736e57d415a8e01ba55e6b245377162219473de9dcbf9caef12bb6834  src/srchelper/srctools/src/IIR2xResampler.cpp
04622ba213581995dd333d43152097565a7f46e9623e806673603e6e18feb231  src/srchelper/srctools/src/LinearResampler.cpp
1a14b4ebe4666273b15e2cb243658e71d0122c57dae9564300d9621b28a13005  src/srchelper/srctools/src/ResamplerModel.cpp
d52b418fd71df68e078fb97e024b9436a6e778a7035c31b5c98265dd8c7bde28  src/srchelper/srctools/src/SincResampler.cpp
```

Re-vet whenever the pin changes.

## Facts checked (2026-11-30)

- `tools/vet_dependency.py --repo munt/munt --tier A`: the repository was created 2011-03-11 (15.7 years) and last pushed 2026-11-14. GitHub
  detects no licence file at the repository root, and the project publishes no GitHub releases, only tags.
- The library has no licence file at the root of the repository, but `mt32emu/COPYING.LESSER.txt` is the LGPL 2.1 and every source file's
  header grants LGPL-2.1-or-later.
- Of the last 100 commits that touch `mt32emu/src`, 94 are by `sergm` (Sergey V. Mikayev), whom the copyright headers name from 2011; the
  other 6 are by four other contributors.
- The tag is 22 days old at the time of vendoring.
- It is source only. We build it from these files, so the shipped object comes from the reviewed source.
- **Runtime behaviour:** no network, process, thread or environment calls. File access is `FileStream.cpp`'s `std::ifstream`, used only by
  `mt32emu_add_rom_file` / `mt32emu_identify_rom_file`; ReMoM uses the `_data` variants, so the library never opens a file. `setlocale` is
  called only under `MT32EMU_INSTALL_DEFAULT_LOCALE`, which is defined only for shared-library builds.

## Gaps (not checked)

- Build reproducibility of the upstream tag: not applicable to how we use it (we build from the vendored source), but the vendored source
  was taken from a `git clone` of the tag, not from a signed archive.
- Account or key compromise of the maintainer: not checkable; partly mitigated because we vendor at a pinned hash.
- Sanctions screening: not applicable to individual contributors in an honest reading, so not screened.
- A line-by-line review of the 11,500 lines was not done. The scan above covered calls with side effects only.

## Licence fit

ReMoM is GPLv3 (`LICENSE.md`). LGPL-2.1-or-later code may be combined into a GPLv3 program, statically linked or not.

## The ROMs

The MT-32 control and PCM ROMs are not part of this dependency and are not in the repository. ReMoM downloads them on the player's choice
(PLAN-AIL-Port.md) and checks their SHA-256 against these values (MT-32 v1.07, identical in both of archive.org's MT-32 ROM sets):

```
a73a06c23ed38370e58a11fb1b86f7ea4c547061a60d7aa62bae446235fd2dff  MT32_CONTROL.ROM  (65536 bytes, Munt id ctrl_mt32_1_07)
d9164063f293410cf33f2f64cdcea6893b44723fe41938e07ec9aef58b406238  MT32_PCM.ROM      (524288 bytes, Munt id pcm_mt32)
```
