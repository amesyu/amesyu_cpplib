"""GCC 16 でも Pages の結合コードから assert を使えることを確認する。"""
import re
from pathlib import Path

from onlinejudge_verify.documentation.front_matter import split_front_matter

# oj-bundle は bits/stdc++.h の後にある cassert を省くので、結合後に検査する。
out = Path(".verify-helper/markdown")
sources = [*Path("src").rglob("*.hpp"), *Path("verify").rglob("*.test.cpp")]
errors = []
for src in sources:
    page = out / (str(src) + ".md")
    meta, _ = split_front_matter(page.read_bytes())
    code = meta["data"]["bundledCode"]
    if not code.strip() or "Traceback (most recent call last)" in code:
        errors.append(f"{src}: oj-bundle failed")
    elif re.search(r"\bassert\s*\(", code) and "#include <cassert>" not in code:
        errors.append(f"{src}: include <cassert> before <bits/stdc++.h>")
if errors:
    raise SystemExit("\n".join(errors))
print(f"Checked {len(sources)} bundles")
