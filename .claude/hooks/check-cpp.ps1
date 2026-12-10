# PostToolUse フック: Write / Edit で C++ ファイルを触ったら g++ -fsyntax-only で構文チェックする。
# 失敗したら exit 2 + stderr でエラーを Claude に返す。対象外のファイルや g++ がない環境では何もしない。

[Console]::InputEncoding  = [Text.Encoding]::UTF8
[Console]::OutputEncoding = [Text.Encoding]::UTF8

$payload = [Console]::In.ReadToEnd() | ConvertFrom-Json
$file = $payload.tool_input.file_path
if (-not $file -or -not (Test-Path -LiteralPath $file -PathType Leaf)) { exit 0 }
if (-not (Get-Command g++ -ErrorAction SilentlyContinue)) { exit 0 }

# リポジトリ内のファイルだけを対象にする
$root = if ($env:CLAUDE_PROJECT_DIR) { $env:CLAUDE_PROJECT_DIR } else { $payload.cwd }
$full = (Resolve-Path -LiteralPath $file).Path
$rootFull = (Resolve-Path -LiteralPath $root).Path.TrimEnd('\', '/') + '\'
if (-not $full.StartsWith($rootFull, [StringComparison]::OrdinalIgnoreCase)) { exit 0 }
$rel = $full.Substring($rootFull.Length)
if ($rel -match '^(\.claude|\.git|\.vscode)[\\/]') { exit 0 }

# .cpp/.hpp などと、拡張子なしのライブラリ (segmenttree, union-find ...) が対象
$name = [IO.Path]::GetFileName($full)
$ext  = [IO.Path]::GetExtension($full).ToLowerInvariant()
$nonCpp = @('vimrc', 'README', 'LICENSE', 'Makefile')
$isCpp = ($ext -in '.cpp', '.hpp', '.h', '.cc') -or ($ext -eq '' -and $name -notin $nonCpp)
if (-not $isCpp) { exit 0 }

$gxxArgs = @('-std=gnu++20', '-fsyntax-only', '-x', 'c++')
$src = Get-Content -LiteralPath $full -Raw
if ($src -notmatch '#\s*include') {
    # #include を持たないライブラリは template/t.cpp に貼る前提なので prelude を前に付ける
    $gxxArgs += @('-include', (Join-Path $PSScriptRoot 'prelude.hpp'))
    # 同じディレクトリの *-template.hpp (例: Graph/graph-template.hpp) にも依存しているとみなす
    Get-ChildItem -LiteralPath (Split-Path $full) -Filter '*-template.hpp' |
        Where-Object { $_.FullName -ne $full } |
        ForEach-Object { $gxxArgs += @('-include', $_.FullName) }
}
$gxxArgs += $full

$out = & g++ @gxxArgs 2>&1 | ForEach-Object { "$_" }
if ($LASTEXITCODE -ne 0) {
    [Console]::Error.WriteLine("g++ 構文チェック失敗: $rel")
    $out | Select-Object -First 40 | ForEach-Object { [Console]::Error.WriteLine($_) }
    exit 2
}
exit 0
