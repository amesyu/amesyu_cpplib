"""Pages の使用例を結合し、ヘッダ・検証・使用例の結合結果を検査する。"""
import re
from pathlib import Path
from tempfile import NamedTemporaryFile

from onlinejudge_verify.documentation.front_matter import merge_front_matter, split_front_matter
from onlinejudge_verify.languages.cplusplus_bundle import Bundler


def check(name, code):
    if not code.strip() or "Traceback (most recent call last)" in code:
        errors.append(f"{name}: oj-bundle failed")
    elif re.search(r'^\s*#\s*include\s*"', code, re.MULTILINE):
        errors.append(f"{name}: unexpanded local include")
    # oj-bundle は bits/stdc++.h の後にある cassert を省くため、GCC 16 向けに検査する。
    elif re.search(r"\bassert\s*\(", code) and "#include <cassert>" not in code:
        errors.append(f"{name}: include <cassert> before <bits/stdc++.h>")


def bundle(code):
    # oj-bundle はパスでキャッシュするため、使用例ごとに別のファイルを使う。
    with NamedTemporaryFile(mode="w", suffix=".cpp") as tmp:
        tmp.write(code)
        tmp.flush()
        bundler = Bundler(iquotes=[Path.cwd()])
        bundler.update(Path(tmp.name))
        return bundler.get().decode().replace(f'"{tmp.name}"', '"main.cpp"')


def bundle_examples(src, body):
    examples = {}
    for section in re.split(r"^## ", body, flags=re.MULTILINE)[1:]:
        title, _, text = section.partition("\n")
        title = title.strip()
        if not title.startswith("使用例"):
            continue
        blocks = re.findall(r"^```cpp[ \t]*\n(.*?)^```[ \t]*$", text, re.MULTILINE | re.DOTALL)
        if not blocks:
            errors.append(f"{src} {title}: missing cpp block")
        examples[title] = [bundle(code) for code in blocks]
        for code in examples[title]:
            check(f"{src} {title}", code)
    return examples


out = Path(".verify-helper/markdown")
sources = [*Path("src").rglob("*.hpp"), *Path("verify").rglob("*.test.cpp")]
errors = []
count = 0
for src in sources:
    page = out / (str(src) + ".md")
    meta, body = split_front_matter(page.read_bytes())
    check(src, meta["data"]["bundledCode"])
    examples = bundle_examples(src, body.decode())
    if examples:
        count += sum(map(len, examples.values()))
        meta["data"]["exampleBundles"] = examples
        page.write_bytes(merge_front_matter(meta, body))
if errors:
    raise SystemExit("\n".join(errors))
print(f"Checked {len(sources)} bundles and {count} examples")
