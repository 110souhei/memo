# PreToolUse フック: Bash / PowerShell で main ブランチへの git push をしようとしたら止める。
#   止める例: git push origin main / git push origin HEAD:main / git push origin :main
#             git push --all / main にいるときの git push や git push origin HEAD
#
# ■ 仕組みの全体像
#   1. Claude がシェルのコマンドを実行する「直前」に、Claude Code がこのスクリプトを起動する。
#      どのタイミングで起動するかは .claude/settings.json の "PreToolUse" に書いてある
#      ("matcher": "Bash|PowerShell" なので、シェルのコマンドを実行するたびに呼ばれる)。
#   2. Claude Code は、これから実行するコマンドの情報を JSON にして標準入力で渡してくる。
#   3. このスクリプトの終了コードで、Claude Code はコマンドを実行するかどうかを決める。
#        exit 0 … 実行してよい (何もしない)
#        exit 2 … 実行を取り消す。標準エラー出力に書いた文章が「止めた理由」として Claude に返る
#      → 実際に push を禁止しているのは、下の Block 関数の中の「exit 2」。
#        スクリプト内で「★ 禁止」と書いた行が、Block を呼んで push を止めている場所。

[Console]::InputEncoding  = [Text.Encoding]::UTF8
[Console]::OutputEncoding = [Text.Encoding]::UTF8

# 守りたいブランチ名。別のブランチも守りたくなったらここを変える
$protected = 'main'

# 標準入力の JSON を読む。中身は次のような形:
#   { "tool_name": "Bash", "cwd": "D:\\memo", "tool_input": { "command": "git push origin main" } }
$payload = [Console]::In.ReadToEnd() | ConvertFrom-Json
$command = [string]$payload.tool_input.command

# 「git … push」を含まないコマンド (ほとんどのコマンドはこれ) は、すぐに exit 0 で通す
if ($command -notmatch '\bgit\b[^;&|\r\n]*\bpush\b') { exit 0 }

# ref が守りたいブランチか判定する ("main" と "refs/heads/main" の両方を main とみなす)
function Test-Protected([string]$ref) {
    $ref -match "^(refs/heads/)?$protected$"
}

# いまチェックアウトしているブランチ名を調べる。
# 「git push」とだけ打つと、いまのブランチが push されるので、その判定に使う
$cwd = if ($payload.cwd) { $payload.cwd } else { $env:CLAUDE_PROJECT_DIR }
$current = (& git -C $cwd rev-parse --abbrev-ref HEAD 2>$null) | Select-Object -First 1

# ★ ここが禁止の本体。
#   理由を標準エラー出力に書いて exit 2 で終わると、Claude Code はコマンドを実行せずに取り消し、
#   この文章を Claude に返す。
function Block([string]$why) {
    [Console]::Error.WriteLine("main ブランチへの push はこのリポジトリでは禁止しています ($why)。作業ブランチに push してください。")
    exit 2
}

# 「git status && git push origin main」のように複数のコマンドがつながっていることがあるので、
# ; && || | や改行で区切って 1 つずつ調べる
foreach ($segment in ($command -split '\r?\n|;|&&|\|\||\|')) {
    # 空白で単語に分け、"git" の後ろにある "push" を探す。なければ push ではないので次へ
    $tokens = @($segment.Trim() -split '\s+' | Where-Object { $_ -ne '' } | ForEach-Object { $_.Trim('"', "'") })
    $gitAt = [Array]::IndexOf($tokens, 'git')
    if ($gitAt -lt 0) { continue }
    $pushAt = [Array]::IndexOf($tokens, 'push', $gitAt)
    if ($pushAt -lt 0) { continue }

    # push の後ろの単語を、オプション (- で始まるもの) と位置引数 (リモート名や refspec) に分ける
    $positional = @()
    $all = $false
    $deleting = $false
    for ($i = $pushAt + 1; $i -lt $tokens.Count; $i++) {
        $t = $tokens[$i]
        if ($t -in '--all', '--mirror', '--branches') { $all = $true; continue }    # 全ブランチを push する指定
        if ($t -in '-d', '--delete') { $deleting = $true; continue }                 # ブランチを削除する指定
        if ($t -in '-o', '--push-option', '--repo', '--receive-pack', '--exec') { $i++; continue }  # 値を 1 つ取るオプションは値ごと飛ばす
        if ($t.StartsWith('-')) { continue }                                         # その他のオプション (-u, --force など) は無視
        $positional += $t
    }

    # ★ 禁止 1: git push --all など。全ブランチを push すると main も含まれる
    if ($all) { Block 'git push --all など、全ブランチを push する指定' }

    # 位置引数の 1 つ目はリモート名 (origin など)、2 つ目以降が refspec (何をどこへ push するか)
    $refspecs = @($positional | Select-Object -Skip 1)

    # ★ 禁止 2: refspec がない「git push」「git push origin」は、いまのブランチを push する。
    #           いま main にいるなら止める
    if ($refspecs.Count -eq 0) {
        if ($current -eq $protected) { Block "いまのブランチが $protected" }
        continue
    }

    # refspec を 1 つずつ調べる。形は「送る側:送り先」(例: HEAD:main)。
    # ":" がなければ送る側と送り先は同じ名前 (例: main は main:main と同じ)。先頭の + は強制 push の印なので外す
    foreach ($spec in $refspecs) {
        $spec = $spec.TrimStart('+')
        if ($spec.Contains(':')) {
            $src, $dst = $spec -split ':', 2
        } else {
            $src = $spec; $dst = $spec
        }
        # ★ 禁止 3: git push origin --delete main (リモートの main を消す)
        if ($deleting -and (Test-Protected $src)) { Block "$protected の削除" }
        # ★ 禁止 4: 送り先が main。git push origin main / HEAD:main / :main (main を消す書き方) など
        if (Test-Protected $dst) { Block "push 先が $protected" }
        # ★ 禁止 5: git push origin HEAD で、いま main にいる (HEAD = main を push することになる)
        if ($dst -eq 'HEAD' -and $current -eq $protected) { Block "HEAD がいまのブランチ $protected" }
    }
}

# どの禁止にも当たらなかったので、exit 0 でコマンドの実行を許可する
exit 0
