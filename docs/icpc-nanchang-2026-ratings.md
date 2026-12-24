# 2026 ICPC 南昌站难度

2026-12-21 根据 [XCPCIO 正式赛完整终榜](https://board.xcpcio.com/icpc/51st/nanchang?group=official)发布 A–M 的 `standings-medal-v1` 评级。5556 条唯一提交均有最终结果，无待判或冻结结果；417 队中 397 支正式队、20 支打星队，393 支正式队至少通过一题。

沿用既有 CF 风格经验刻度，不加入题面模型先验。金银铜来自官方 `config.medal.official` 的 40 / 80 / 120 枚配置，累计名次分界为第 40 / 120 / 240 名。按官方秒/毫秒、罚时及并列规则重放完整提交，并用独立实现逐队核对 AC 集合、题数、罚时、最后 AC、逐题错误次数及奖牌。

| 题号 | Rating | 正式队 AC / 397 |
| --- | ---: | ---: |
| A | 3300 | 0 |
| B | 3300 | 0 |
| C | 800 | 393 |
| D | 1800 | 187 |
| E | 3300 | 0 |
| F | 3300 | 0 |
| G | 1100 | 351 |
| H | 2000 | 150 |
| I | 2900 | 9 |
| J | 2200 | 80 |
| K | 3100 | 2 |
| L | 3000 | 6 |
| M | 2700 | 21 |

金银铜末队分别为 5 题 / 724 分钟、4 题 / 690 分钟、2 题 / 143 分钟；稳牌题数为 6 / 5 / 3。Rating 是非官方训练估分，零通过题沿用 3100–3500 的稀疏证据区间。

2026-12-24 对照 [QOJ 5616](https://qoj.ac/contest/5616) 核实 A–M 对应 30487–30499，保留题目 ID 与全部原评级。原站需要登录并加入比赛组。练习墙已收录 13 份中文题面、非官方题解、渐进提示和 C++17 代码。

[验证脚本](../scripts/validate_nanchang_2026.py) 可用支持 GNU C++17 的编译器离线重跑。执行 `python3 scripts/validate_nanchang_2026.py --cxx g++` 会编译全部源码并核验样例与独立测试。C、J 检查构造，G 模拟交互，其他题与独立枚举、模拟或区间动态规划对照。详见[验证报告](../src/qq_cf_bot/catalog/regional_editorial_validation_nanchang_2026.json)。当前版本未提交 QOJ。

匿名快照 `src/qq_cf_bot/catalog/historical_standings/icpc2026nanchang.json` 仅含匿名编号、正式身份、最终 AC、题数、罚时和奖牌。源文件 URL、SHA-256 与快照哈希写入 `regional_2026_sources.json`。通过 `build_release` 可离线重建全部 13 题；本次定向合并南昌，其他比赛目录、已有 1323 题评级及统计保持原值。
