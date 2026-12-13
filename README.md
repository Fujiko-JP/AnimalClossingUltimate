[README.md](https://github.com/user-attachments/files/36276742/README.md)
# Animal Crossing Ultimate — 第1弾

対象：とびだせ どうぶつの森 JPN無印  
Title ID：`0004000000086200`  
出力名：`AnimalCrossingUltimate.3gx`

## 重要：CTRPF依存関係

このフォルダーはCTRPluginFramework Blank Templateを土台にした**差し替え用ソース一式**です。
`devkitpro/devkitarm:latest` だけではCTRPluginFramework (`libctrpf`) が自動で入るとは限りません。

最初にPabloMK7版CTRPluginFramework Blank TemplateをGitHubの「Use this template」で新規リポジトリ化してください。そのテンプレートが持つCTRPF依存関係の導入方法・必要なライブラリ・ヘッダーを維持してください。

**`.github/workflows/build.yml` はBlank Template側の既存ファイルをそのまま残してください。**
そのワークフローにはテンプレート固有の依存関係準備が含まれる可能性があり、内容を確認せずに上書きするとビルド不能になるためです。今回の配布物には、未検証の代替ワークフローを入れていません。

## ファイルの配置

- `Makefile` → リポジトリ直下
- `plugin.plgInfo` → リポジトリ直下
- `3gx.ld` → リポジトリ直下
- `source/main.cpp` → `source/` 内
- `.github/workflows/build.yml` → Blank Templateの既存ファイルを維持（上書きしない）

Blank Templateの既存 `Includes`、`Assets`、ワークフロー、CTRPFライブラリを削除・上書きしないでください。

## 第1弾の機能

- 11カテゴリの日本語メニュー骨格
- 起動・メニュー表示確認
- 未実装項目は説明メッセージのみ
- ゲームメモリへの書き込み・オンライン操作なし

## 文字表示について

ソースはUTF-8で保存します。CTRPFの使用フォントが日本語グリフを持たない場合、コンパイルできても日本語が正しく表示されない可能性があります。日本語フォント対応は別途検証が必要です。

## ビルド後

GitHubリポジトリの Actions → 成功した Build → Artifacts → `AnimalCrossingUltimate-JPN` から `.3gx` を取得します。

## 参考

- https://github.com/PabloMK7/CTRPluginFramework-BlankTemplate
- https://github.com/PabloMK7/CTRPluginFramework-BlankTemplate/releases
