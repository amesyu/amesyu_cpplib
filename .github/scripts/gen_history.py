#!/usr/bin/env python3
"""src/ 以下の @brief を持つ各ファイルについて, 最終更新日時と commit 履歴を書き出す.

- 各ファイルの @brief の直下に @link, @date (最終更新日時, JST), @commit (その commit hash) を順に書き込む
- 標準出力に HISTORY.md (全 commit 履歴) を出力する

使い方: python3 .github/scripts/gen_history.py > HISTORY.md
ヘッダと commit のリンク先には環境変数 GITHUB_REPOSITORY (owner/repo) を使う.
この自動更新自体の commit ("[auto-history] ...") は履歴から除外する.
"""
import os
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BRIEF = re.compile(r"@brief\s+(.+)")
HEADER = re.compile(
    r"^(?P<brief>(?P<indent>.*?)@brief[ \t]+.+\n)"
    r"(?:(?P=indent)@(?:link|date|commit)[ \t]+.*\n)*",
    re.M,
)
AUTO_COMMIT = "^\\[auto-history\\]"
REPO = os.environ.get("GITHUB_REPOSITORY", "amesyu/amesyu_cpplib")


def git_log(path: Path) -> list[tuple[str, str, str]]:
    out = subprocess.run(
        ["git", "log", "--follow", "--invert-grep", f"--grep={AUTO_COMMIT}", "--date=format-local:%Y-%m-%d %H:%M",
         "--format=%H%x09%ad%x09%s", "--", str(path.relative_to(ROOT))],
        cwd=ROOT, capture_output=True, text=True, check=True,
        env={**os.environ, "TZ": "Asia/Tokyo"},
    ).stdout
    return [tuple(line.split("\t", 2)) for line in out.splitlines() if line]


def update_header(path: Path, log: list[tuple[str, str, str]]) -> None:
    text = path.read_text(encoding="utf-8")
    m = HEADER.search(text)
    if not m or not log:
        return
    sha, date, _ = log[0]
    indent = m.group("indent")
    rel = path.relative_to(ROOT).as_posix()
    stamp = (
        f"{indent}@link https://github.com/{REPO}/blob/main/{rel}\n"
        f"{indent}@date {date} (JST)\n"
        f"{indent}@commit {sha[:7]}\n"
    )
    updated = text[:m.end("brief")] + stamp + text[m.end():]
    if updated != text:
        path.write_text(updated, encoding="utf-8")


def commit_link(sha: str) -> str:
    return f"[`{sha[:7]}`](https://github.com/{REPO}/commit/{sha})"


def main() -> None:
    entries = []
    for path in sorted((ROOT / "src").rglob("*.hpp")):
        m = BRIEF.search(path.read_text(encoding="utf-8"))
        if not m:
            continue
        log = git_log(path)
        update_header(path, log)
        entries.append((m.group(1).strip(), path, log))

    print("# History\n")
    print("各機能 (`@brief` を持つファイル) の最終更新日時と commit 履歴です (JST).")
    print("このファイルは CI (`.github/workflows/gen-history.yml`) が自動生成します. 手で編集しないでください.\n")
    print("| 機能 | ファイル | 最終更新 | commit |")
    print("| --- | --- | --- | --- |")
    for brief, path, log in entries:
        rel = path.relative_to(ROOT).as_posix()
        if log:
            sha, date, _ = log[0]
            print(f"| {brief} | [{rel}]({rel}) | {date} | {commit_link(sha)} |")
        else:
            print(f"| {brief} | [{rel}]({rel}) | (未コミット) | |")

    for brief, path, log in entries:
        rel = path.relative_to(ROOT).as_posix()
        print(f"\n## {brief}\n")
        print(f"`{rel}`\n")
        if not log:
            print("(未コミット)")
            continue
        print(f"<details><summary>commit 履歴 ({len(log)})</summary>\n")
        print("| 日時 | commit | message |")
        print("| --- | --- | --- |")
        for sha, date, subject in log:
            subject = subject.replace("|", "\\|")
            print(f"| {date} | {commit_link(sha)} | {subject} |")
        print("\n</details>")


if __name__ == "__main__":
    main()
