(() => {
    function createActions(pre) {
        const block = pre.closest('figure, .highlighter-rouge') || pre;
        const heading = block.previousElementSibling;
        const row = document.createElement('div');
        row.className = 'code-heading';
        if (heading?.matches('h2, .function-title') || heading?.querySelector(':scope > strong:only-child')) {
            heading.before(row);
            row.append(heading);
        } else {
            block.before(row);
        }
        const actions = document.createElement('div');
        actions.className = 'code-actions';
        row.append(actions);
        return actions;
    }

    function addButton(actions, className, label) {
        const button = document.createElement('button');
        button.type = 'button';
        button.className = 'code-btn ' + className;
        button.textContent = label;
        actions.append(button);
        return button;
    }

    // 各欄の C++ ブロックと展開版を順番に対応させ、入出力例は対象から外す。
    const bundles = new Map();
    for (const group of document.querySelectorAll('.source-code, .usage-example')) {
        const blocks = group.querySelectorAll('figure pre, .language-cpp pre');
        const templates = group.querySelectorAll('template');
        blocks.forEach((pre, index) => {
            bundles.set(pre, templates[index]?.content.querySelector('code'));
        });
    }

    for (const code of document.querySelectorAll('pre > code')) {
        const pre = code.parentElement;
        const actions = createActions(pre);
        const bundled = bundles.get(pre);
        if (bundled) {
            const button = addButton(actions, 'code-bundle-btn', 'Bundle');
            button.addEventListener('click', () => {
                const active = pre.classList.toggle('is-bundled');
                pre.replaceChildren(active ? bundled : code);
                pre.scrollTop = pre.scrollLeft = 0;
                button.textContent = active ? 'Unbundle' : 'Bundle';
            });
        }

        const copy = addButton(actions, 'code-copy-btn', 'Copy');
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
})();
