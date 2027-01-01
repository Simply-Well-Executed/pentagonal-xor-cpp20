<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR qualification literal dependency index R01

Audited PR #703 source be60e92247e37db26e1a92142917f256869437f2, tree 3d5fcbb963a76c7925e23e75619ca4fae1427344. Companion to [inventory index](QUASTAR-QUALIFICATION-INVENTORY-INDEX-R01.md) and [handover](QUASTAR-COMPLETE-INVENTORY-QUALIFICATION-HANDOVER-R01.md). All 38 authored fixtures include PROMIBARB R02; ITEM14 also directly includes PRECISE R13; ITEM21 also directly includes somewhatjiggywithitlonga. This table transcribes literal include directives from the source reads at that revision; path identities resolved against full recursive Git tree. Graph reachability and missing-node check performed author-side. It is lexical, not MSVC /showIncludes, /sourceDependencies, preprocessor, actual link closure or toolchain header enumeration. Conditional directives, macro-expanded includes, forced includes, generated inputs, SDK/compiler implicit dependencies and effective flags require native verification. Source files and headers not changed.

## Material STD-free blocker

The common lexical include graph reaches shared/toolong_ratio.hpp 50d122462456431e328b94aa157dbcd658801351 and shared/toolong.hpp 514d343bec0a9bdd1a517eea928df509ed42776d. These files contain standard-library include directives inside normal include guards, std::string, std::vector, std::domain_error and other std:: constructs. This is a concrete source-level dependency conflict under strict no-STD source policy, not a native binary finding. Even a fixture that never calls a legacy function can acquire its transitive header. Do not declare all fixtures STD-free from their own direct includes or absence of direct std:: tokens. Example observed path:

PROMIBARB R02 -> HEXIBITE R01 -> ARCTANGENTAL COREAO R03 -> TRI TRANSPHASE R02 -> LYNCH LAGARD R01 -> WATTAGE PROJECTION R02 -> BINOMIALPHASINGQUASTAR PLANQUE BRIDGE R02 -> BINOMIALPHASINGQUASTAR R01 -> TERSILE PLANQS R03 -> TEMPERATURE ARC INTEGRATION R02 -> TEMPERATURE REVORIE CALANDER R01 -> CALANDER -> CONCERTO_DENOMINATION -> CONCERTO_TEMPORAL -> CONCERTO -> THAIZARKEEPERS -> OPTIMAL_TIMELINE -> GLONASS_REVERSE_01 -> GLONASS_REVERSE_02 -> GLONASS_REVERSE_03 -> GLONASS_REVERSE_04 -> REACTOR_FORMULIUM_REVISION_02 -> FLYORFLEE -> ROLLAPONG -> POLLYLONG -> EXACTTOOLONG -> FOLDINGTOOLONG -> TOOLONGFRACTIONS -> toolong_ratio -> toolong.

No proof of emitted CRT, allocation, exception or POSIX imports from that fact alone. Inspect actual preprocessed translation units and object/binary evidence; source criterion HOLD now. No change of dependency, include guard, frozen record, policy, or workaround authorized. See handover QH-01 for separately authorized remediation review, CLEAN_FOLD before any proposed optimization.

## Literal include graph

147 distinct repository headers, 198 literal repository-header edges; common PROMIBARB root reaches 138 distinct repository headers. Standard header tokens: `<algorithm>`, `<cstddef>`, `<cstdint>`, `<ostream>`, `<stdexcept>`, `<string>`, `<string_view>`, `<utility>`, `<vector>`. Repeated edges preserved by parent, not duplicate node identities. All table paths exact relative to repository root; leaf denotes no literal include directives found in read source, not no runtime dependencies.

| Header path | Git blob SHA1 | Direct literal dependencies |
|---|---|---|
|include/BOOLEANSTAR_CALCI_FIVEFOLD.hpp|e468657cd78772e02af9a9660cb4973fd534f5a7|(none)|
|include/BOOLEANSTAR_CALCI_THEORYMID.hpp|9ce08d10724903a07ad49accd782980406b6e6df|`include/BOOLEANSTAR_CALCI_FIVEFOLD.hpp`|
|include/JSTAR_Independent_SHA256.hpp|f3b4dd23e4c9752bcfe84523b9fa1b52383663be|(none)|
|shared/AERODYNAMIX.hpp|529a84747d0f7e080472eac2ba56589d1b229787|(none)|
|shared/ALLOY.hpp|9e1bdee6d6e58e1eee237199d43e052e6869f83f|(none)|
|shared/ATOMICTOOLONG.hpp|9e06f3ef952b8b31dfff3a6664fa333a56a8e94e|`shared/HALTEDTOOLONG.hpp`|
|shared/BIOFIZZ_BINOMIALPHASINGQUASTAR_PLANQUE_BRIDGE_R02.hpp|d51ace1389273601d86e07a474544a51d10137b3|`shared/BIOFIZZ_BINOMIALPHASINGQUASTAR_R01.hpp`, `shared/PRINTEXAS_FAECALCULATOR.hpp`|
|shared/BIOFIZZ_BINOMIALPHASINGQUASTAR_R01.hpp|60cada33672e45ab5bbdcea43722f6784b2be98c|`shared/BIOFIZZ_TERSILE_PLANQS_R03.hpp`|
|shared/BIOFIZZ_OMEGA_THETA_ALONZ_CYCLE_R02.hpp|b93ec26b0089a8cee32ffba774a529d7338e56d5|`shared/BIOFIZZ_OMEGA_THETA_LAB_R01.hpp`|
|shared/BIOFIZZ_OMEGA_THETA_LAB_R01.hpp|5eb0dbb3401465583c978d1584a2388d401b0475|(none)|
|shared/BIOFIZZ_PRECISE_R13.hpp|cd6127257cbb4dfec5d173a76ed35122adcec2f9|`shared/BIOFIZZ_TARGETTING_TR04_R12.hpp`|
|shared/BIOFIZZ_QUASTAR_ARCTANGENTAL_COREAO_R03.hpp|5cd34455f1b650f1de7e653b40d99d04acb4fdb7|`shared/BIOFIZZ_QUASTAR_TRI_TRANSPHASE_R02.hpp`|
|shared/BIOFIZZ_QUASTAR_JIG_FREQUENCY_R01.hpp|874b7a18dcfbc82e169722c770557cd26a53381e|(none)|
|shared/BIOFIZZ_QUASTAR_LYNCH_LAGARD_R01.hpp|fc7ac5651220ea07b457f4c8167c2a65eabea4f8|`shared/BIOFIZZ_QUASTAR_WATTAGE_PROJECTION_R02.hpp`, `shared/BIOFIZZ_QUASTAR_PHASE_LOOPBACK_R01.hpp`|
|shared/BIOFIZZ_QUASTAR_PHASE_LOOPBACK_R01.hpp|cc2cacdc9ff87c0588237dd6cdd79200c89d7c36|`shared/BIOFIZZ_BINOMIALPHASINGQUASTAR_R01.hpp`|
|shared/BIOFIZZ_QUASTAR_TONAR_HEXIBITE_R01.hpp|1a11eb893267611e7f96d01c474be5b13adcd362|`shared/BIOFIZZ_QUASTAR_ARCTANGENTAL_COREAO_R03.hpp`|
|shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp|a8d34c4234be04263aaa2a5c8219dd4891ff8c03|`shared/BIOFIZZ_QUASTAR_TONAR_HEXIBITE_R01.hpp`|
|shared/BIOFIZZ_QUASTAR_TRI_TRANSPHASE_R02.hpp|461d5e372bc8c70ccd571c565f232b48f9e71378|`shared/BIOFIZZ_QUASTAR_LYNCH_LAGARD_R01.hpp`, `shared/somewhatjiggywithitlonga.hpp`|
|shared/BIOFIZZ_QUASTAR_WATTAGE_PROJECTION_R02.hpp|4f9482eb0aad3c372ddcbdcc81aa95fddfb77814|`shared/BIOFIZZ_QUASTAR_JIG_FREQUENCY_R01.hpp`, `shared/BIOFIZZ_BINOMIALPHASINGQUASTAR_PLANQUE_BRIDGE_R02.hpp`|
|shared/BIOFIZZ_SOLDAT_CROWN_USAFACTS_R07.hpp|60c34557302aed4023f3302cf0f078ce2f41c49b|`shared/BIOFIZZ_SOLDAT_EGYPTIAN_HAIRCUT_R06.hpp`|
|shared/BIOFIZZ_SOLDAT_EGYPTIAN_HAIRCUT_R06.hpp|6ff41cd67304e280ee4c9a80066f4824c358bb89|`shared/BIOFIZZ_SOLDAT_XXFOLD_R05.hpp`|
|shared/BIOFIZZ_SOLDAT_TRENDING_R08.hpp|8b746396cfdc9eef0594beff62cd2274a52b0a31|`shared/BIOFIZZ_SOLDAT_CROWN_USAFACTS_R07.hpp`|
|shared/BIOFIZZ_SOLDAT_XXFOLD_R05.hpp|92162f06b2739fc25d097e8f8411359362148fc3|(none)|
|shared/BIOFIZZ_SOLDAT_XXX_R09.hpp|4021818e9a09498659f71ee914d60888f670f6a6|`shared/BIOFIZZ_SOLDAT_TRENDING_R08.hpp`|
|shared/BIOFIZZ_TARGETTING_TR04_R12.hpp|99bdf195ed857c6314acea2eaaa3701240e1bc55|`shared/BIOFIZZ_TRENDING_TR03_R11.hpp`|
|shared/BIOFIZZ_TEMPERATURE_ARC_INTEGRATION_R02.hpp|5795992a7c1791fbeed853a5d6edccc166b84eaf|`shared/BIOFIZZ_TEMPERATURE_REVORIE_CALANDER_R01.hpp`|
|shared/BIOFIZZ_TEMPERATURE_REVORIE_CALANDER_R01.hpp|72090fd326a952a1c750c88c3b17fa9c87f70e7d|`shared/CALANDER.hpp`, `shared/BIOFIZZ_OMEGA_THETA_ALONZ_CYCLE_R02.hpp`|
|shared/BIOFIZZ_TERSILE_PLANQS_R03.hpp|8b83e85d25715bf672840d3cea33149bb87588b0|`shared/BIOFIZZ_TEMPERATURE_ARC_INTEGRATION_R02.hpp`|
|shared/BIOFIZZ_TRENDING_TR03_R11.hpp|b5e60eae7e79cfa69e11300dab0d848ef0c5b5c5|`shared/BIOFIZZ_TRENDING_XX_R10.hpp`|
|shared/BIOFIZZ_TRENDING_XX_R10.hpp|2697e471f8a1a54cda13cd5c57d3c1a57a737e85|`shared/BIOFIZZ_SOLDAT_XXX_R09.hpp`|
|shared/BOOLEANSTAR.hpp|0eeea4896aa1ea71186fd37c00ba75966a871dbf|`shared/PENTASTAR.hpp`, `shared/XAND.hpp`|
|shared/CALANDER.hpp|71422eb24f9236d5e364d9f22bbb2e1eedfd74d5|`shared/CONCERTO_DENOMINATION.hpp`, `shared/CONCERTO_GREGORIAN.hpp`, `shared/CONCERTO_CHINA_SCHEDULE.hpp`|
|shared/CONCERTO_CHINA_SCHEDULE.hpp|e9de9bbb60beb021e2eb445440996ccd001b6840|`shared/CONCERTO_GREGORIAN.hpp`, `shared/DIMEPIECE.hpp`|
|shared/CONCERTO_DENOMINATION.hpp|4534c8c41ef51a7f992354cd6a7b6699ec219e2a|`shared/CONCERTO_TEMPORAL.hpp`, `shared/SLACKLINE.hpp`|
|shared/CONCERTO_GREGORIAN.hpp|132cb4c4625cac3fffe588d3a750e4146fe00629|`shared/CONCERTO_TEMPORAL.hpp`|
|shared/CONCERTO_TEMPORAL.hpp|1570827ad8827ecac79b3f3c53861363f9caed23|`shared/CONCERTO.hpp`, `shared/TIMETHARVING.hpp`|
|shared/CONCERTO.hpp|cc07450ff1c72c9dfa9631e5f7a6a578db1fd31e|`shared/YURGUL.hpp`, `shared/INFINITI_RATIONAL.hpp`, `shared/THAIZARKEEPERS.hpp`, `shared/SUMMERDINGTINGSTAR.hpp`|
|shared/DIMEPIECE.hpp|55f8ed8406c57bfde6ea4cb6e31417cdc9c30f41|`shared/TIMETHARVING.hpp`, `include/JSTAR_Independent_SHA256.hpp`|
|shared/ELECTRICSLIDES.hpp|7f0099bd38943e1fc63a2f23acc66ffa49d6dd98|(none)|
|shared/equilibirium_policy.hpp|9d33dd62d10cc1be299aaf3bcb92f98c6ebdab3f|(none)|
|shared/eulers_jig_canonical.hpp|c6c4cff88fe2d9afd7d4d5c9c93871cec214081a|(none)|
|shared/EXACTTOOLONG.hpp|773f87692f4fc275048eda35c51a3866e120813a|`shared/toolong_q62_core.hpp`, `shared/slidingtoolong.hpp`, `shared/FOLDINGTOOLONG.hpp`, `shared/ATOMICTOOLONG.hpp`|
|shared/FLYORFLEE.hpp|aed31264c26cb336d3a5ec174e3e1e411adfb6ce|`shared/ROLLAPONG.hpp`, `shared/physics_lab_formulium.hpp`|
|shared/FOLDINGTOOLONG.hpp|c9209f9db0a84ca0adb0799e55ee2cbfcf6678c0|`shared/TOOLONGFRACTIONS.hpp`|
|shared/GLONASS_DRAVENSONGRIDGE.hpp|b099fabdad65c647288db3ec379c521442eb7622|`shared/NEVERSTARGON.hpp`|
|shared/GLONASS_LINKING_TWIST.hpp|613122846e1f341e81a6fd7427f2a742d31eb617|`shared/GLONASS_SYMBOL_DISPLAY_R02.hpp`, `shared/GLONASS_OCTOBER11.hpp`|
|shared/GLONASS_MEASUREMENT_FOLD_R01.hpp|a9d684bb8967db3a23402ef9f4d5207c972e7cfa|`shared/GLONASS_MEASUREMENT_TOPOLOGY_R01.hpp`, `include/BOOLEANSTAR_CALCI_THEORYMID.hpp`|
|shared/GLONASS_MEASUREMENT_SUBDIVISION_R01.hpp|8217c02ee594b3f3b3e6e62cf77c6ac2a36db04b|`shared/GLONASS_MEASUREMENT_FOLD_R01.hpp`|
|shared/GLONASS_MEASUREMENT_TOPOLOGY_R01.hpp|0001d3b11bb7d09bc15c01f4b18a49fa86f5953f|`shared/SILVERTHREAD_07.hpp`, `shared/GLONASS_MODEL_SET_SCENE.hpp`, `include/BOOLEANSTAR_CALCI_FIVEFOLD.hpp`|
|shared/GLONASS_MODEL_SET_SCENE.hpp|bd8c5b3c42e60db2cdf20557bb75dda0ca525f28|`shared/NEVERSTARGON.hpp`, `shared/GLONASS_DRAVENSONGRIDGE.hpp`|
|shared/GLONASS_MOSS.hpp|2c178518088e961227a2588d2a8a706cf7c111ae|`shared/PLANTEDBIGPANGBANG.hpp`|
|shared/GLONASS_OCTOBER11_LADDERDI_R02.hpp|545b2a4bb6c1292c5aab98ff18f2b30e0defa2e7|`shared/GLONASS_OCTOBER11.hpp`, `shared/GLONASS_LINKING_TWIST.hpp`|
|shared/GLONASS_OCTOBER11_LADDERDI_R03.hpp|0381db5e16494c39bb77b0a41a8ad6070f2644b6|`shared/GLONASS_OCTOBER11_LADDERDI_R02.hpp`|
|shared/GLONASS_OCTOBER11.hpp|9c0a387dcd021468867f5d847b1a665eff11eb4d|(none)|
|shared/GLONASS_ORCHARD_PHASERS.hpp|d811a9eab5f9f080e44842b0fe5b85a7b319d27a|`shared/PHASINGSTAR.hpp`, `shared/GLONASS_QUASER_LADDER_5D.hpp`, `shared/GLONASS_V_DAY_D_DAY.hpp`|
|shared/GLONASS_QUASER_LADDER_5D.hpp|ae6baecdac48c0d4478ada034d9c8c6114ce3139|`shared/PHASINGSTAR.hpp`, `shared/GLONASS_LINKING_TWIST.hpp`, `shared/RULER.hpp`, `include/BOOLEANSTAR_CALCI_THEORYMID.hpp`|
|shared/GLONASS_RASTER23D_CPU_SHADER.hpp|06739d6a3910f472bee5dd7ffd9817fe036d8e83|`shared/GLONASS_VERTEX23D_FREE_AXIS.hpp`|
|shared/GLONASS_RETURN_01_02.hpp|190cf9095bc0a446c7ed5563b9527b0c711b69d2|`shared/SILVERTHREAD_03_REVISION_04.hpp`|
|shared/GLONASS_RETURN_03.hpp|03fbeb3d7929bfc2e94a86baf00b6b58703fab27|(none)|
|shared/GLONASS_RETURN_04.hpp|204ec1775f6f3928385d35419ea8023279fd30e6|`shared/GLONASS_RETURN_03.hpp`|
|shared/GLONASS_RETURN_05.hpp|4800fecaffca970f36f35f7b72fe498bd1ce4861|`shared/GLONASS_RETURN_04.hpp`|
|shared/GLONASS_RETURN_06.hpp|2f7f3f67b0b155b311ac1682e8434ac66c1868c2|`shared/GLONASS_RETURN_05.hpp`|
|shared/GLONASS_RETURN_07.hpp|dc718b6c0d6fdd693ec594eb73342584050b4ad8|`shared/GLONASS_RETURN_06.hpp`|
|shared/GLONASS_RETURN_08.hpp|d4f9c06963736c90962e49b006eab05c4a9fe7f1|`shared/GLONASS_RETURN_07.hpp`|
|shared/GLONASS_RETURN_09.hpp|92d8fb548d44006c61da2025a3eac8ba51b140ef|`shared/GLONASS_RETURN_08.hpp`|
|shared/GLONASS_RETURN_10.hpp|d094984a80548b0b18b26b64a01f76b0e9c794be|`shared/GLONASS_RETURN_09.hpp`|
|shared/GLONASS_RETURN_11.hpp|c1ea2cacd92ff8f8863b16b47b42d7ba543db27d|`shared/GLONASS_RETURN_10.hpp`|
|shared/GLONASS_REVERSE_01.hpp|1d7831850f1cbe255409984b8f7bec8bd7a260ea|`shared/GLONASS_REVERSE_02.hpp`, `shared/JEWLIESTLONSTAR.hpp`|
|shared/GLONASS_REVERSE_02.hpp|f2081562a709438b19823bee4771717f292e3013|`shared/GLONASS_RETURN_01_02.hpp`, `shared/GLONASS_REVERSE_03.hpp`|
|shared/GLONASS_REVERSE_03.hpp|aab5fe16756f575daa0c011400eeef4bf6d1ccea|`shared/GLONASS_REVERSE_04.hpp`|
|shared/GLONASS_REVERSE_04.hpp|fa24b4d9615ec949135a9e03e4d5519dec1228fc|`shared/REACTOR_FORMULIUM_REVISION_02.hpp`, `shared/GLONASS_RETURN_04.hpp`, `shared/redux.hpp`|
|shared/GLONASS_REVERSE_05.hpp|c7d9db6df29904f3ecd7971a821002dbebf68451|`shared/GLONASS_REVERSE_06.hpp`|
|shared/GLONASS_REVERSE_06.hpp|df735611bfb06c14b73dc5bb271b7485caac87a7|`shared/GLONASS_REVERSE_07.hpp`, `shared/PENTAGONAL_BRIDGE.hpp`, `shared/LIGAR.HPP`, `shared/PLANTEDBIGPANGBANG.hpp`, `shared/GLONASS_MOSS.hpp`, `shared/GLONASS_ORCHARD_PHASERS.hpp`, `shared/GLONASS_OCTOBER11.hpp`, `shared/GLONASS_V_DAY_D_DAY.hpp`, `shared/GLONASS_OCTOBER11_LADDERDI_R02.hpp`, `shared/GLONASS_OCTOBER11_LADDERDI_R03.hpp`|
|shared/GLONASS_REVERSE_07.hpp|0a91d2be8869604acf499e4169c7592938c0832e|`shared/GLONASS_REVERSE_08.hpp`|
|shared/GLONASS_REVERSE_08.hpp|d7605dd53b9d1ea5fe390228fa9141afb92642e4|`shared/GLONASS_REVERSE_11_10_09.hpp`|
|shared/GLONASS_REVERSE_11_10_09.hpp|6e588e5e543c2881012d4b9c892583203a426a6e|`shared/GLONASS_RETURN_11.hpp`|
|shared/GLONASS_SYMBOL_DISPLAY_R02.hpp|16f417c4e6439c6e947b05467f2e1ba4b11e8235|`shared/GLONASS_SYMBOL_SEQUENCE_R01.hpp`|
|shared/GLONASS_SYMBOL_DISPLAY_R03.hpp|9d6b9f792c8f768f24bd899de02fe89afa8f93d1|`shared/GLONASS_SYMBOL_DISPLAY_R02.hpp`, `shared/GLONASS_V_DAY_D_DAY.hpp`|
|shared/GLONASS_SYMBOL_SEQUENCE_R01.hpp|814873b2a447d7260766ee36531ddf5fdb193144|`shared/GLONASS_MEASUREMENT_SUBDIVISION_R01.hpp`|
|shared/GLONASS_V_DAY_D_DAY.hpp|d33b73f64c56b44b342469ccc1ee2a2fd51bc891|`shared/GLONASS_OCTOBER11_LADDERDI_R03.hpp`|
|shared/GLONASS_VERTEX23D_BONVOYAGE.hpp|42edc382785995e4cca209c11041abdbcb75b641|`shared/GLONASS_VERTEX23D_REMSTAR.hpp`|
|shared/GLONASS_VERTEX23D_FREE_AXIS.hpp|e5e2cc8ab7fc4ff20333eb42e8fe3ac0350f33d2|`shared/GLONASS_VERTEX23D_YAGI.hpp`|
|shared/GLONASS_VERTEX23D_REMSTAR.hpp|6cfdacb3ca06c85452792994cdd84856989931e5|`shared/GLONASS_VERTEX23D_SPLENDID.hpp`|
|shared/GLONASS_VERTEX23D_SPLENDID.hpp|33bd02d520398312286a2c184a70457df593163b|`shared/GLONASS_RASTER23D_CPU_SHADER.hpp`|
|shared/GLONASS_VERTEX23D_YAGI.hpp|456ef6d56e94ac9864323f1b43cf5cd0652ace36|`shared/NEVERSTARGON.hpp`|
|shared/HALTEDTOOLONG.hpp|626019cfb6697b4d73bc31f2bac46c38da8de864|`shared/TOOLONGFRACTIONSEXPANSION.hpp`|
|shared/INFINITI_RATIONAL.hpp|ead50a84c9a5d5fdd7b264cbca36709cc20d0d10|(none)|
|shared/JEWLIESTLONSTAR.hpp|148cfe2e941397e3fc38a980f87c745c33d1776f|(none)|
|shared/LAMBOSIS.hpp|ef53434dce32093acbb3bef4820bb30a3cd0e823|(none)|
|shared/LIGAR.HPP|ba600e490056e4de4b5243c0d79ee58c7037c08c|`shared/GLONASS_VERTEX23D_BONVOYAGE.hpp`|
|shared/NATURAL_LAW.hpp|f66a8a530ccbff78423cbb94e74629bbfdaf2f4c|(none)|
|shared/NEVERSTARGON.hpp|cca01fa0f3eeabd1fdb052af15e4b597cf2c9337|(none)|
|shared/OPTIMAL_TIMELINE.hpp|031174e770762ce86aec3b1840c4a5c7803114fa|`shared/PENTAGONAL_BRIDGE.hpp`, `shared/OPTIMAL.hpp`, `shared/GLONASS_OCTOBER11.hpp`, `shared/GLONASS_V_DAY_D_DAY.hpp`, `shared/GLONASS_OCTOBER11_LADDERDI_R02.hpp`, `shared/GLONASS_OCTOBER11_LADDERDI_R03.hpp`, `shared/RULER.hpp`, `shared/GLONASS_REVERSE_01.hpp`|
|shared/OPTIMAL.hpp|be0c233d83f17cb5a22827634b8b1dff527fd8de|`shared/GLONASS_REVERSE_06.hpp`|
|shared/PENTAGONAL_BRIDGE.hpp|e5bcf1ad266ba0b24ea36b63bd3787d3bad86708|`shared/PENTASTAR.hpp`, `shared/GLONASS_LINKING_TWIST.hpp`|
|shared/PENTASTAR.hpp|5d2c5148c41caedea20566eb992669475cb4e208|(none)|
|shared/PHASINGSTAR_PRECISION12_R02.hpp|e20333cd13a7e11f543e5572a36a6b44cd6cc247|`shared/PHASINGSTAR.hpp`, `shared/GLONASS_OCTOBER11.hpp`, `shared/GLONASS_V_DAY_D_DAY.hpp`, `shared/GLONASS_SYMBOL_DISPLAY_R02.hpp`, `shared/GLONASS_SYMBOL_DISPLAY_R03.hpp`, `shared/SUPERPLEX.hpp`|
|shared/PHASINGSTAR.hpp|df9ad54751fb5f99518de0fd3736312a592edbfa|`shared/BOOLEANSTAR.hpp`|
|shared/physicals_swimming.hpp|bf67bce63bf410cffe7117d8649f6f84bc62d9ea|(none)|
|shared/physics_lab_formulium.hpp|9956d65317d59d00f5f6e949aa7aab69b3d01df9|`shared/SUPERTOOLONG.hpp`|
|shared/physics_lab_geometry.hpp|76bd9a99232a5b207ddc1ed00b34b4cd0cab3bf1|`shared/NEVERSTARGON.hpp`, `shared/LIGAR.HPP`, `shared/PLANTEDBIGPANGBANG.hpp`, `shared/GLONASS_MOSS.hpp`, `shared/SUPERPLEX.hpp`, `shared/PHASINGSTAR.hpp`, `shared/PHASINGSTAR_PRECISION12_R02.hpp`, `shared/GLONASS_QUASER_LADDER_5D.hpp`, `shared/ALLOY.hpp`|
|shared/PLANTEDBIGPANGBANG.hpp|c80352bb21e01133644587f72a064d0dc7e6f900|`shared/LIGAR.HPP`|
|shared/PLATINIUM_TREE.hpp|06dc777f42f51d6519b5b67d3d33da7325abd581|`shared/PLATINIUM.hpp`|
|shared/PLATINIUM.hpp|ba83205923ecd0afd31521a153eb851f7e2b80f9|(none)|
|shared/POLLYLONG.hpp|3c10a3525b534d899fa3b86539b30822902bd30f|`shared/EXACTTOOLONG.hpp`|
|shared/precision_rounding_policy_001.hpp|f700fafa72cbb30b1a1bec350f82fd2606fd39b1|(none)|
|shared/PRINTEXAS_FAECALCULATOR.hpp|2a1587ed03ee2de3f9a0878922afef1c3bf30ee5|`shared/SCANNINGSTAR.hpp`, `shared/PRINTEXAS_HYPERNION.hpp`|
|shared/PRINTEXAS_FART_WIDTHS.hpp|5dcdc2e470f27aa60c582ca0a48e96d8aac782ed|(none)|
|shared/PRINTEXAS_GOLDILOCKS_VEC9A.hpp|4c771c6322222d4eaee6d34177bf5dddbf5fd16f|`shared/PRINTEXAS_FART_WIDTHS.hpp`|
|shared/PRINTEXAS_HYPERNION.hpp|105fc59867e606600441852d497ffbe1c04616d6|`shared/PRINTEXAS_GOLDILOCKS_VEC9A.hpp`|
|shared/QUARTERPHASE.hpp|7c9b2d31ea47b714bb06d0f06e70622b66d7cd66|(none)|
|shared/REACTOR_FORMULIUM_REVISION_02.hpp|51ccce6c7332713ee8c2cd4082d466d94ead460b|`shared/REACTOR_FORMULIUM.hpp`, `shared/RULER.hpp`, `shared/FLYORFLEE.hpp`|
|shared/REACTOR_FORMULIUM.hpp|94dcd9ec6381711ed23092f81c52035d5b52f0b1|`shared/GLONASS_REVERSE_05.hpp`, `shared/physics_lab_formulium.hpp`, `shared/physics_lab_geometry.hpp`, `shared/spherroid.hpp`, `shared/physicals_swimming.hpp`, `shared/ELECTRICSLIDES.hpp`, `shared/sigma_form_geometry.hpp`, `shared/NATURAL_LAW.hpp`, `shared/AERODYNAMIX.hpp`, `shared/LAMBOSIS.hpp`|
|shared/redux.hpp|0a7760d716c6a7912bb5a625076b271dd6f17fe6|(none)|
|shared/ROLLAPONG.hpp|8fd977ffe98364efcd621837a88af800e53f3535|`shared/POLLYLONG.hpp`|
|shared/RULER.hpp|cea9bb5c8dca0d84108e183e4f20678f3c40846d|`shared/redux.hpp`, `shared/equilibirium_policy.hpp`|
|shared/SCANNINGSTAR.hpp|9cbabd7fdc6d67e79333f1b00302f06cf8d65353|(none)|
|shared/sigma_form_geometry.hpp|8581825f8d3be798de4a3f92f7658299719b4a45|(none)|
|shared/SILVERTHREAD_02_REVISION_02.hpp|f882e2c1aff626df848cb0016c7e49f6d04b85db|`shared/SILVERTHREAD_02.hpp`|
|shared/SILVERTHREAD_02.hpp|ffabb872b81e44dc941dc5b2fd4766a110b0b6df|`shared/JEWLIESTLONSTAR.hpp`|
|shared/SILVERTHREAD_03_REVISION_02.hpp|fa708ba74528be6052dcfb5b9e1a1fc1b213e65c|`shared/SILVERTHREAD_03.hpp`, `shared/SILVERTHREAD_07.hpp`|
|shared/SILVERTHREAD_03_REVISION_03.hpp|c0cafe9a9d4648a8c8f4e0278a1a8b1cbe47b851|`shared/SILVERTHREAD_03_REVISION_02.hpp`|
|shared/SILVERTHREAD_03_REVISION_04.hpp|8e9e516a762ac42d0df7cb4f4c05f21f6d8d9aa2|`shared/SILVERTHREAD_03_REVISION_03.hpp`, `shared/SILVERTHREAD_02_REVISION_02.hpp`|
|shared/SILVERTHREAD_03.hpp|e6875333c80484be8e92542db2958177aa844dc5|`shared/JEWLIESTLONSTAR.hpp`|
|shared/SILVERTHREAD_07.hpp|59f3b10e48c3cbd4fe85672249a5f427aa0f93f4|`shared/JEWLIESTLONSTAR.hpp`|
|shared/SLACKLINE.hpp|63671b62ee640d8cbd0e874e7c92d2e17499b1a6|`shared/CONCERTO.hpp`|
|shared/slidingtoolong.hpp|b0bd4e5f60ca5d91f08931ed3cf48c9cd60ea371|`shared/eulers_jig_canonical.hpp`|
|shared/somewhatjiggywithitlonga.hpp|4ea3f8ef4ca463ac77b3b78748e4f5b2d3f35888|(none)|
|shared/spherroid.hpp|ed5dc367d1820b9f30c4deae39e3329ddf20b350|(none)|
|shared/SUMDINGTINGSTAR.hpp|b16298293624c48a1e9ed0b7fb6717a2e9207d3e|`shared/SUMTINGSTAR.hpp`|
|shared/SUMMARIZATION.hpp|e68572b7edbc21ee2e22168d0b91a1cf1e8de2cb|`shared/SUMSTAR.hpp`|
|shared/SUMMERDINGTINGSTAR.hpp|b206a3193205e5f20ebf3c5a412484bbbc1896c6|`shared/SUMDINGTINGSTAR.hpp`|
|shared/SUMSTAR.hpp|51a57bf1133612c51eb0edd45e8f6d9367fe448b|`shared/PLATINIUM_TREE.hpp`|
|shared/SUMTINGSTAR.hpp|836c185755bd9f011b85425ebfc3b935cf8e2472|`shared/SUMMARIZATION.hpp`|
|shared/SUPERPLEX.hpp|b09c07dc9b602a6e168094a89fb08ab4830e2501|`shared/GLONASS_MODEL_SET_SCENE.hpp`|
|shared/SUPERTOOLONG.hpp|4fa3d56d73d3dc64a817dd8e6d954a455efab9de|(none)|
|shared/THAIZARKEEPERS.hpp|4fae37031510a8dc9baecb616d7e71bb1ec809b9|`shared/OPTIMAL_TIMELINE.hpp`|
|shared/TIMETHARVING.hpp|5d99d364ab90bbe3b0657428ec1b1f54d13a1daa|`shared/THAIZARKEEPERS.hpp`, `shared/BOOLEANSTAR.hpp`|
|shared/toolong_q62_core.hpp|fd09151f20e31dfecc22d4da981e27fd8c9ccc0a|(none)|
|shared/toolong_ratio.hpp|50d122462456431e328b94aa157dbcd658801351|`shared/toolong.hpp`, `shared/precision_rounding_policy_001.hpp`, `<string>`, `<utility>`|
|shared/toolong.hpp|514d343bec0a9bdd1a517eea928df509ed42776d|`<algorithm>`, `<cstddef>`, `<cstdint>`, `<ostream>`, `<stdexcept>`, `<string>`, `<string_view>`, `<utility>`, `<vector>`|
|shared/TOOLONGFRACTIONS.hpp|7bf870b40dfea94e2a1d0d83fbd4383b434d8096|`shared/YEAGERFWA.hpp`, `shared/toolong_ratio.hpp`|
|shared/TOOLONGFRACTIONSEXPANSION.hpp|5de4052148d2801b810a7ca1130fa21a895e7509|`shared/FOLDINGTOOLONG.hpp`|
|shared/XAND.hpp|3e6dac9e027d1cf877602f0c2d192a02effb81e3|(none)|
|shared/YEAGERFWA.hpp|0c51b9c51b3fc990a2cc826a53551d3fbb655ac5|`shared/physics_lab_formulium.hpp`|
|shared/YEARICLE.hpp|1897ef6b26251d81fcb81dc2de0b49520e5d81e3|`shared/QUARTERPHASE.hpp`|
|shared/YURGUL.hpp|ebcc1314a2b5a8204bcb82c82b494c28c1d4798e|`shared/YEARICLE.hpp`|

Source graph only; no compile, link or execution, no external SDK or system-header closure. No physical/RF, clinical, accessibility or legal qualification. Native NOT_TESTED, independent PENCE HOLD, RELEASE HOLD.
