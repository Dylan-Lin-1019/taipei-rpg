# 台北物語 Taipei RPG

115 學年度第 1 學期 程式設計 期末專案（第一版，文字介面）

以臺北市為背景的開放世界角色扮演遊戲。玩家在 **7 天**內往返 **公館、西門町、信義區**，
和 NPC 對話、接受委託、打工賺錢、購買道具、和混混與詐騙集團戰鬥。
你做的選擇（尤其是要不要接「可疑的包裹」）會影響善惡值與最後的結局。

## 編譯與執行（macOS / Linux）

需要 `g++`（macOS 安裝 Xcode Command Line Tools 即可：`xcode-select --install`）。

```bash
make        # 編譯，產生執行檔 taipei_rpg
make run    # 編譯並執行
make clean  # 刪除編譯產生的檔案
```

沒有 `make` 也可以直接用一行指令編譯：

```bash
g++ -std=c++11 -Wall -Iinclude src/*.cpp -o taipei_rpg
./taipei_rpg
```

### 用 VS Code 開啟

1. VS Code → 檔案 → 開啟資料夾，選 `PD Game`。
2. 按 `Cmd+Shift+B` 會執行 `make` 編譯。
3. 在 VS Code 內建終端機（`` Ctrl+` ``）輸入 `make run` 開始玩（遊戲需要鍵盤輸入，請在終端機裡執行）。
4. 建議安裝 Microsoft 的「C/C++」擴充套件，可以有語法提示。

Windows（Dev-C++ / Code::Blocks / Visual Studio）：把 `include/` 加進 include 路徑，`src/` 裡所有 `.cpp` 加進專案即可。
終端機請使用 UTF-8 才能正確顯示中文。

## 怎麼玩

- 每個動作都會花時間：打工、移動、探索。每天 8:00 開始，超過 24:00 會累倒在路邊。
- **移動**：捷運最快但要錢；YouBike 便宜；走路免費但最累。晚上不搭捷運可能會遇到混混。
- **和人說話**：NPC 可能會給你任務，或是你正在送東西給他。
- **四處探索**：如果有「打倒敵人」任務，探索就會找到目標；否則可能撿到錢或遇到混混。
- **背包**：吃東西回 HP、喝飲料回體力、裝備會永久提升力量或幸運。
- **睡覺**：在公館（租屋處）免費；其他地方要花 $200 住旅館。
- **存檔**：選單 9 會存到 `savegame.txt`，開場選「讀取存檔」即可繼續。
- 第 7 天結束後依照任務、存款、善惡值決定結局（共 5 種）。

## 程式架構

```
include/            標頭檔（類別宣告）
  Character.h       角色抽象父類別（純虛擬函式 getRole）
  Player.h          玩家：金錢、體力、經驗、善惡值、背包
  Enemy.h           敵人父類別 + Thug / Scammer / ScamBoss 三種子類別
  NPC.h             可對話的 NPC
  Item.h            道具父類別 + Food / Drink / Equipment 三種子類別
  Location.h        地點：NPC、商店、打工
  Quest.h           任務：送東西 / 打倒敵人、前置任務、互斥任務
  Game.h            遊戲規則與狀態（不碰 cin / cout）
  ConsoleUI.h       文字介面（只負責輸入輸出）
src/                對應的 .cpp 實作與 main.cpp
```

```
Character (抽象)
 ├── Player
 ├── NPC
 └── Enemy (抽象)
      ├── Thug       街頭混混：一般攻擊
      ├── Scammer    詐騙車手：有機率騙走玩家的錢
      └── ScamBoss   詐騙首腦：每三回合一次重擊

Item (抽象)
 ├── Food       回復 HP
 ├── Drink      回復體力
 └── Equipment  永久提升能力
```

### 用到的課程觀念

| 觀念 | 在哪裡 |
|---|---|
| 類別、建構子、`protected`、`static const` | `Character`（沿用課程的 `EXP_LV = 100`） |
| 繼承 | `Player` / `NPC` / `Enemy` 繼承 `Character`；三種道具繼承 `Item` |
| 多型、虛擬函式、抽象類別 | `Enemy::attack()`、`Item::use()`、`Character::getRole() = 0` |
| 運算子多載 | `operator<<`（角色、道具、任務）、`Player::operator+=`（加錢）、`Location::operator==`、`Quest::operator<` |
| 動態記憶體 `new` / `delete` | `Game` 管理玩家、敵人與道具圖鑑 |
| `vector`、`string` | 背包、地點清單、任務清單、訊息 |
| 檔案讀寫 `ifstream` / `ofstream` | `Game::save()` / `Game::load()` |
| 例外處理 `throw` / `try` / `catch` | 存讀檔失敗時丟出 `runtime_error`，由介面接住 |
| 標頭檔與多個 .cpp | `include/` + `src/`，用 `Makefile` 一起編譯 |

### 邏輯與介面分離（為之後的圖形介面做準備）

`Game` 類別完全不使用 `cin` / `cout`：
介面呼叫 `game.travel(...)`、`game.combatAttack()` 等函式，
`Game` 把要顯示的文字放進訊息佇列，介面再用 `game.takeMessages()` 取出來顯示。

之後要改成圖形介面（例如 SFML）時，只要新增一個 `GuiUI` 類別取代 `ConsoleUI`，
用滑鼠點擊呼叫同樣的 `Game` 函式、把 `takeMessages()` 的文字畫在畫面上即可，
遊戲規則不需要重寫。

## 之後可以擴充的方向

- 更多地點（台北車站、士林夜市、淡水……）與地點之間的距離表
- 更多 NPC、支線任務與對話選項
- 隨機事件（下雨、捷運誤點、夜市特價）
- SFML 圖形介面：地圖畫面、角色立繪、戰鬥動畫
