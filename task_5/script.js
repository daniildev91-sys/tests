(function () {
    const buttons = document.querySelectorAll('.font-btn');
    const body = document.body;

    buttons.forEach(function (btn) {
        btn.addEventListener('click', function () {
            buttons.forEach(function (b) {
                b.classList.remove('active');
            });
            btn.classList.add('active');

            body.className = body.className
                .split(' ')
                .filter(function (c) { return !c.startsWith('font-'); })
                .join(' ');

            body.classList.add('font-' + btn.getAttribute('data-font'));
        });
    });
})();