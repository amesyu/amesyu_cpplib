(() => {
    function addButton(pre, className, label) {
        const button = document.createElement('button');
        button.type = 'button';
        button.className = 'code-btn ' + className;
        button.textContent = label;
        pre.parentElement.append(button);
        return button;
    }

    for (const code of document.querySelectorAll('pre > code')) {
        const pre = code.parentElement;
        pre.parentElement.classList.add('code-block');
        const copy = addButton(pre, 'code-copy-btn', 'Copy');
        copy.addEventListener('click', async () => {
            try {
                await navigator.clipboard.writeText(pre.textContent);
                copy.textContent = 'Copied!';
            } catch {
                copy.textContent = 'Failed';
            }
            setTimeout(() => { copy.textContent = 'Copy'; }, 800);
        });
    }

    // 各欄の C++ ブロックと展開版を順番に対応させ、入出力例は対象から外す。
    for (const group of document.querySelectorAll('.source-code, .usage-example')) {
        const blocks = group.querySelectorAll('figure pre, .language-cpp pre');
        const templates = group.querySelectorAll('template');
        blocks.forEach((pre, index) => {
            const original = pre.querySelector('code');
            const bundled = templates[index]?.content.querySelector('code');
            if (!bundled) return;

            const button = addButton(pre, 'code-bundle-btn', 'Bundle');
            button.addEventListener('click', () => {
                const active = pre.classList.toggle('is-bundled');
                pre.replaceChildren(active ? bundled : original);
                pre.scrollTop = pre.scrollLeft = 0;
                button.textContent = active ? 'Unbundle' : 'Bundle';
            });
        });
    }
})();
