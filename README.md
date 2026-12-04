# BATONS MK.17 — BEAK

顔を追い、声で会話するキャタピラロボット。

<img src="images/main.jpg" width="420" alt="MK.17">

- 資料の日付: 2024-06-01
- 作者: 三好陽向 (Hinata Miyoshi)

## 概要

- HuskyLensで顔を自動追尾(首の上下+車体の旋回)
- LD3320で音声認識、音声合成LSIで返事 → 会話が成立
- 手で基板などを固定(はんだ作業の補助)
- 赤外線の送受信で家電制御(現在のコードでは該当部分がコメントアウト)
- 2400mAhの強力なバッテリー
- 5VとVCCに2200μFのコンデンサーを入れて電源を安定化

## 音声コマンド(コード上の発音表記)

| 発音 | 意味 |
|---|---|
| `na ma e` / `yi ke` | 呼びかけ |
| `oh a you` | おはよう |
| `a li ga tou` | ありがとう |
| `mi ji` / `yi da li` | 右 / 左 |
| `han da` | はんだ作業 |
| `ka mu` | 来い |
| `pa wa da uun` | パワーダウン |
| `ca un se ru` | キャンセル |
| `yi esu` | イエス |
| `sha si un` | 写真 |

## 分かった課題

- 消費電力が大きくすぐ再起動する。サーボは一つずつ動かすのが良い
- コンデンサーを付けるのは基本にする
- LD3320の聞き取りミス(中国語向けらしく日本語が苦手)

## ハードウェア

| 項目 | 内容 |
|---|---|
| カメラ | HuskyLens |
| 音声認識 | LD3320 |
| 首サーボ | D27 |
| 肩・腕サーボ | 右 D24 / D23、左 D25 / D33 |
| モーター | D29〜D32、ENA D5 / ENB D6 |
| 音声LSI | Serial1、再生状態 D28 |

## プログラム

- [`firmware/Beak/Beak.ino`](firmware/Beak/Beak.ino) — 本体プログラム

使用ライブラリ: HUSKYLENS, ld3320, Servo

再ビルドは未確認。

## ギャラリー

<img src="images/01.jpg" width="420">
<img src="images/02.jpg" width="420">
<img src="images/03.jpg" width="420">
<img src="images/04.jpg" width="420">
<img src="images/05.jpg" width="420">
<img src="images/06.jpg" width="420">

## 補足

- 3Dデータ `Beak_3Ddate.f3d` (約79MB) は未収録

## BATONSシリーズ

[MK.1](https://github.com/Hinata-344/BATONS_MK.1_FOS) / [MK.2](https://github.com/Hinata-344/BATONS_MK.2) / [MK.3](https://github.com/Hinata-344/BATONS_MK.3_MAICR) / [MK.4](https://github.com/Hinata-344/BATONS_MK.4_QWPR) / [MK.5](https://github.com/Hinata-344/BATONS_MK.5_Tricycle) / [MK.6](https://github.com/Hinata-344/BATONS_MK.6_QuickBlast) / [MK.7](https://github.com/Hinata-344/BATONS_MK.7_RhinoBike) / [MK.8](https://github.com/Hinata-344/BATONS_MK.8_BigLion) / [MK.9](https://github.com/Hinata-344/BATONS_MK.9_TankGun) / [MK.10](https://github.com/Hinata-344/BATONS_MK.10_WildRush) / [MK.11](https://github.com/Hinata-344/BATONS_MK.11_Diablo) / [MK.12](https://github.com/Hinata-344/BATONS_MK.12_Advance) / [MK.13](https://github.com/Hinata-344/BATONS_MK.13_TinyCompanion) / [MK.14](https://github.com/Hinata-344/BATONS_MK.14_Tony2) / [MK.15](https://github.com/Hinata-344/BATONS_MK.15_RollingShell) / [MK.16](https://github.com/Hinata-344/BATONS_MK.16_SparkleChaser) / **MK.17** / [MK.18](https://github.com/Hinata-344/BATONS_MK.18_Gobbler) / [MK.19](https://github.com/Hinata-344/BATONS_MK.19)
