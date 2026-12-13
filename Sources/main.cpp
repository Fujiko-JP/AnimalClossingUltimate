#include <3ds.h>
#include <CTRPluginFramework.hpp>

namespace CTRPluginFramework
{
    static void NotImplemented(MenuEntry *)
    {
        MessageBox(
            "Animal Crossing Ultimate",
            "この機能はまだ実装されていません。\n"
            "ゲームのバージョンとメモリ構造を確認してから追加します。"
        )();
    }

    static MenuEntry *Info(const std::string &name)
    {
        return new MenuEntry(name, NotImplemented, "第1弾：メニュー骨格");
    }

    static MenuFolder *MakeFolder(const std::string &name,
                                  const std::initializer_list<MenuEntry *> &items)
    {
        return new MenuFolder(name, "カテゴリ", items);
    }

    static void InitMenu(PluginMenu &menu)
    {
        // 01. 経済・ステータス
        menu += MakeFolder("01. 経済・ステータス", {
            Info("手持ちベル"),
            Info("ATM貯金"),
            Info("ふるさとチケット"),
            Info("南の島メダル"),
            Info("バッジ管理"),
            Info("ローン管理"),
            Info("カブ価・買取設定")
        });

        // 02. アイテム管理
        menu += MakeFolder("02. アイテム管理", {
            Info("アイテムID入力"),
            Info("アイテム名検索"),
            Info("ポケット管理"),
            Info("アイテム使用設定"),
            Info("カタログ管理"),
            Info("コンプリートセット")
        });

        // 03. 村・ワールド編集
        menu += MakeFolder("03. 村・ワールド編集", {
            Info("アイテム配置"),
            Info("範囲配置・消去"),
            Info("雑草・花の管理"),
            Info("樹木・季節管理"),
            Info("建物・公共事業"),
            Info("地形・タイル編集")
        });

        // 04. プレイヤー
        menu += MakeFolder("04. プレイヤー", {
            Info("移動速度"),
            Info("座標・ブックマーク"),
            Info("ワープ"),
            Info("物理演算"),
            Info("外見変更"),
            Info("リアクション")
        });

        // 05. 通信・オンライン保護
        menu += MakeFolder("05. 通信・オンライン保護", {
            Info("接続状態表示"),
            Info("通信状態監視"),
            Info("異常データ通知"),
            Info("チャット補助"),
            Info("スマホ連携")
        });

        // 06. 住人・NPC
        menu += MakeFolder("06. 住人・NPC", {
            Info("住人一覧"),
            Info("住人情報"),
            Info("引っ越し管理"),
            Info("キャンプ場"),
            Info("NPCリアクション")
        });

        // 07. 時間・天候
        menu += MakeFolder("07. 時間・天候", {
            Info("時刻管理"),
            Info("日付管理"),
            Info("天候変更"),
            Info("季節変更")
        });

        // 08. 施設・公共事業
        menu += MakeFolder("08. 施設・公共事業", {
            Info("商店街"),
            Info("公共事業"),
            Info("自宅管理"),
            Info("施設管理")
        });

        // 09. カメラ・画面
        menu += MakeFolder("09. カメラ・画面", {
            Info("フリーカメラ"),
            Info("HUD表示"),
            Info("撮影補助")
        });

        // 10. システム
        menu += MakeFolder("10. システム", {
            Info("設定"),
            Info("バックアップ情報"),
            Info("プラグイン情報"),
            Info("バージョン情報")
        });

        // 11. 隠し機能・ネタ
        menu += MakeFolder("11. 隠し機能・ネタ", {
            Info("おもしろ演出"),
            Info("プレイヤー演出"),
            Info("実験機能")
        });
    }

    void PatchProcess(FwkSettings &)
    {
        // No game memory patches in the foundation build.
    }

    void OnProcessExit(void)
    {
        // No persistent patches to restore in the foundation build.
    }

    int main(void)
    {
        PluginMenu *menu = new PluginMenu(
            "Animal Crossing Ultimate",
            0, 1, 0,
            "とびだせ どうぶつの森 JPN無印向け\n"
            "第1弾：日本語メニュー・基盤確認"
        );

        menu->SynchronizeWithFrame(true);
        InitMenu(*menu);
        menu->Run();

        delete menu;
        return 0;
    }
}
