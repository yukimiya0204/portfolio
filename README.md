# DirectXTex の導入手順

このプロジェクトでは、テクスチャの読み込みに **DirectXTex** を使います。
次の手順で、ビルドして、プロジェクトに設定してください。

## 事前に必要なもの

- Visual Studio 2022（「C++ によるデスクトップ開発」のワークロード）
- Windows SDK（上のワークロードに含まれます）

## 1. DirectXTex を入手する

次の URL から、DirectXTex を入手します。

https://github.com/Microsoft/DirectXTex

- **zip をダウンロード**する（緑の「Code」ボタン → 「Download ZIP」）、または `git clone` する
- 入手したフォルダを、分かりやすい場所に置く（例：`C:\dev\DirectXTex`）

> 以降、このフォルダを `C:\dev\DirectXTex` として説明します。
> 違う場所に置いた場合は、読み替えてください。
> **日本語や空白を含むパスは、避けてください。**

## 2. DirectXTex をビルドする

1. `C:\dev\DirectXTex` の中にある、ソリューションファイルを開く
   - Visual Studio 2022 の場合：`DirectXTex_Desktop_2022_Win10.slnx`（環境によっては `.sln`）
   - 名前の `2022` の部分は、使っている Visual Studio のバージョンで変わります
2. 上部のツールバーで、次のように設定する
   - **ソリューション構成**：`Debug`
   - **ソリューションプラットフォーム**：`x64`
3. メニューの「ビルド」→「ソリューションのビルド」を実行する
4. 次の場所に、`DirectXTex.lib` ができていれば、成功

```
C:\dev\DirectXTex\DirectXTex\Bin\Desktop_2022_Win10\x64\Debug\DirectXTex.lib
```

> `Release` で動かす場合は、`Release` 構成でも、同じようにビルドしてください。

## 3. プロジェクトに設定する

自分のプロジェクトを右クリック →「プロパティ」を開き、
上部の **構成** と **プラットフォーム** を、**`Debug`** と **`x64`** にしてから設定します。

### 3-1. インクルードディレクトリ（ヘッダーの場所）

「C/C++」→「全般」→「追加のインクルードディレクトリ」に、次の2つを追加します。

```
C:\dev\DirectXTex\DirectXTex
C:\dev\DirectXTex\Common
```

### 3-2. ライブラリディレクトリ（.lib の場所）

「リンカー」→「全般」→「追加のライブラリディレクトリ」に、次を追加します。

```
C:\dev\DirectXTex\DirectXTex\Bin\Desktop_2022_Win10\x64\Debug
```

パスの意味は、次のとおりです。

| 部分 | 意味 |
|---|---|
| `Desktop_2022_Win10` | Visual Studio のバージョン（2022 の場合） |
| `x64` | ソリューションプラットフォーム |
| `Debug` | ソリューション構成 |

### 3-3. ライブラリファイル名

「リンカー」→「入力」→「追加の依存ファイル」に、次を追加します。

```
DirectXTex.lib
```

（または、ソースコードの先頭に `#pragma comment(lib, "DirectXTex.lib")` と書きます）

## 4. 動作確認

次の行が、エラーなく、ビルドできれば、設定は完了です。

```cpp
#include <DirectXTex.h>
```

## うまくいかないとき

| エラー | 原因と対処 |
|---|---|
| `DirectXTex.h` が開けない | 3-1 の、インクルードディレクトリが、違う。パスを、確認する |
| `LNK1104: DirectXTex.lib を開けない` | 3-2 のパスが違う、または、手順 2 のビルドが、終わっていない |
| `LNK2019: 外部シンボルが未解決` | 3-3 の `DirectXTex.lib` を、追加していない |
| 構成（Debug / Release）を、変えたら、エラー | **構成ごとに**、3-1〜3-3 の設定が、必要。`Debug` を、`Release` に、変えて、同じ設定を、行う |
| `d3dx12.h` が、見つからない | `Common` フォルダが、追加されているか確認する |


