# オセロAI 自動強化学習トレーナー (GitHub Codespaces 実行ガイド)

このリポジトリは、自己対局（Self-Play）と深層強化学習を用いてオセロAIを育成するスクリプト（`learn.py`）を含んでいます。
GitHub Codespaces 上で環境構築から学習の実行、学習済みモデルの出力までをスムーズに行うための手順です。

---

## 1. Codespaces の起動と推奨スペック

1. GitHubリポジトリページの **Code** ボタンをクリックし、**Codespaces** タブから **Create codespace on main** を選択します。
2. 学習速度を向上させるため、可能であれば **4-core** 以上のマシンタイプ、または GPU インスタンスを選択することを推奨します（CPU環境でも動作します）。

---

## 2. 環境構築（依存ライブラリのインストール）

Codespaces が起動したら、画面下部の **ターミナル（Terminal）** を開き、以下のコマンドを実行して必要な Python ライブラリをインストールします。

```bash
pip install --upgrade pip
pip install torch numpy tqdm onnx
```

> **補足**: Codespaces の CPU 環境で容量やダウンロード時間を節約したい場合は、CPU版の PyTorch を指定してインストールできます。
> ```bash
> pip install torch --index-url https://download.pytorch.org/whl/cpu
> pip install numpy tqdm onnx
> ```

---

## 3. 学習の実行方法

### 基本的な実行（デフォルト設定）
以下のコマンドで学習を開始します。進行状況はターミナル上のプログレスバーで確認できます。

```bash
python learn.py
```

### 高速化・テスト実行（CPU環境向け）
CPU環境で動作確認をしたい場合や、1サイクルあたりの時間を短縮したい場合は、先読み探索を無効化（`--no-lookahead`）し、対局数を減らして実行します。

```bash
python learn.py --cycles 5 --games 20 --no-lookahead
```

### コマンドライン引数一覧

| オプション | デフォルト値 | 説明 |
| :--- | :---: | :--- |
| `--cycles` | `20` | 自動強化学習の総サイクル数 |
| `--games` | `100` | 1サイクルあたりの自己対局数 |
| `--epochs` | `5` | 1サイクルあたりのニューラルネットワーク学習エポック数 |
| `--batch-size` | `256` | 学習時のミニバッチサイズ |
| `--lr` | `0.0008` | 学習率（Learning Rate） |
| `--buffer-size` | `200000` | 経験リプレイバッファに保持する最大サンプル数 |
| `--eval-games` | `40` | 各サイクル終了後に行うランダムAIとの評価対局数 |
| `--no-lookahead` | `False` | 指定すると自己対局時の1手先読み探索を無効化し、処理を高速化します |

---

## 4. 出力されるファイルについて

学習が進行すると、カレントディレクトリに以下のファイルが自動生成・更新されます。

* **`othello_weights.pth`**: 最新サイクルの PyTorch モデル重みファイル（再実行時に自動で読み込まれ、続きから学習できます）。
* **`othello_best_weights.pth`**: ランダムAIとの評価戦で最も高い勝率（および平均石差）を記録したベストモデルの重みファイル。
* **`othello_model.onnx`**: Webアプリや他言語環境での推論に利用できる ONNX 形式のモデルファイル。

---

## 5. 長時間学習を行う際の注意点（Codespaces）

* **タイムアウト防止**: GitHub Codespaces は操作がない状態が続くと一定時間（デフォルト30分）で自動停止します。長時間の学習を回す場合は、VS Code の設定または GitHub のユーザー設定から **Default idle timeout** を長めに変更しておくことをお勧めします。
* **ファイルの保存**: Codespaces を削除するとローカルの生成ファイルも消去されます。学習完了後は、生成された `.pth` や `.onnx` ファイルを右クリックして **Download...** から手元にダウンロードするか、Git にコミットしてプッシュしてください。