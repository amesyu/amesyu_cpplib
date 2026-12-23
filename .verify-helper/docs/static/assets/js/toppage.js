(() => {
    const input = document.getElementById('library-search');
    const status = document.getElementById('search-status');
    const normalize = text => text.normalize('NFKC').toLowerCase().replace(/[-_]/g, '');

    const groups = Array.from(document.querySelectorAll('.file-group'), group => {
        const categories = Array.from(group.querySelectorAll('.category-index a'), link => {
            const category = document.getElementById(link.hash.slice(1));
            const files = Array.from(category.querySelectorAll('li'), file => ({
                file,
                text: normalize(file.textContent + ' ' + file.dataset.search),
            }));
            return { category, link, files };
        });
        return { group, categories };
    });

    function filter() {
        const words = normalize(input.value).split(/\s+/).filter(Boolean);
        const counts = [];
        for (const { group, categories } of groups) {
            let matches = 0;
            for (const { category, link, files } of categories) {
                let count = 0;
                for (const { file, text } of files) {
                    file.hidden = !words.every(word => text.includes(word));
                    if (!file.hidden) ++count;
                }
                category.hidden = link.hidden = count === 0;
                link.querySelector('span').textContent = count;
                matches += count;
            }
            group.hidden = matches === 0;
            if (matches) {
                const name = group.id === 'library' ? 'ライブラリ' : '検証';
                counts.push(name + ' ' + matches + ' 件');
            }
        }
        for (const link of document.querySelectorAll('.file-group > .index-heading a')) {
            link.hidden = document.getElementById(link.hash.slice(1)).hidden;
        }
        status.textContent = counts.length ? counts.join('・') : '一致する項目がありません';
    }

    input.addEventListener('input', filter);
    window.addEventListener('pageshow', filter);
    filter();
    input.closest('.file-search').hidden = false;
})();
