/* ==================================================================
 * 移动端通用日期时间选择器（滚轮，按 mode 决定列）
 *   mode: 'datetime'(默认,年月日时分) | 'date'(年月日) | 'month'(年月)
 * 用法：
 *   TmsDatepicker.open({
 *       value: Date | 'YYYY-MM-DD HH:mm',   // 初始值，缺省为当前时间
 *       mode: 'datetime' | 'date' | 'month', // 选择粒度，可选
 *       minYear: 2016, maxYear: 2030,        // 年份范围，可选
 *       title: '选择时间',                    // 标题，可选
 *       onConfirm: function (str) { ... }    // 确认回调，str 按 mode 格式化
 *   })
 *   TmsDatepicker.close()
 * 依赖：页面存在 .page 容器（position: relative），首次 open 时自动注入 DOM
 * 样式：css/datepicker.css
 * ================================================================== */
(function (window, document) {
    'use strict';

    var ITEM_H = 40;
    var $mask, $dp, $body, currentOnConfirm, currentMode;
    var initialized = false;
    var cols = []; // { el, values, index, timer }

    function pad(n) {
        return n < 10 ? '0' + n : '' + n;
    }

    function range(start, end) {
        var arr = [];
        for (var i = start; i <= end; i++) {
            arr.push(i);
        }
        return arr;
    }

    function init() {
        if (initialized) {
            return;
        }
        var container = document.querySelector('.page') || document.body;

        $mask = document.createElement('div');
        $mask.className = 'dp-mask';

        $dp = document.createElement('div');
        $dp.className = 'dp';
        $dp.innerHTML =
            '<div class="dp-head">'
            + '<button class="dp-cancel" type="button">取消</button>'
            + '<span class="dp-title">选择时间</span>'
            + '<button class="dp-confirm" type="button">确认</button>'
            + '</div>'
            + '<div class="dp-body"><div class="dp-center-line"></div></div>';

        container.appendChild($mask);
        container.appendChild($dp);

        $body = $dp.querySelector('.dp-body');

        $mask.addEventListener('click', close);
        $dp.querySelector('.dp-cancel').addEventListener('click', close);
        $dp.querySelector('.dp-confirm').addEventListener('click', confirm);

        initialized = true;
    }

    function highlight(col) {
        var items = col.el.querySelectorAll('.dp-item');
        for (var i = 0; i < items.length; i++) {
            if (i === col.index) {
                items[i].classList.add('selected');
            } else {
                items[i].classList.remove('selected');
            }
        }
    }

    function makeCol(values, selectedValue) {
        var index = values.indexOf(selectedValue);
        if (index < 0) {
            index = 0;
        }
        var el = document.createElement('div');
        el.className = 'dp-col';
        var html = '<div class="dp-col-pad"></div>';
        for (var i = 0; i < values.length; i++) {
            html += '<div class="dp-item">' + values[i] + '</div>';
        }
        html += '<div class="dp-col-pad"></div>';
        el.innerHTML = html;
        $body.appendChild(el);

        var col = { el: el, values: values, index: index, timer: null };
        el.addEventListener('scroll', function () {
            onScroll(col);
        });
        return col;
    }

    function onScroll(col) {
        // 实时高亮当前居中的项
        var idx = Math.round(col.el.scrollTop / ITEM_H);
        idx = Math.max(0, Math.min(col.values.length - 1, idx));
        col.index = idx;
        highlight(col);
        // 滚动停止后吸附到整格
        if (col.timer) {
            clearTimeout(col.timer);
        }
        col.timer = setTimeout(function () {
            col.el.scrollTop = col.index * ITEM_H;
        }, 120);
    }

    function parseValue(v) {
        if (v instanceof Date) {
            return v;
        }
        if (typeof v === 'string') {
            // 依次尝试：'YYYY-MM-DD HH:mm' / 'YYYY-MM-DD' / 'YYYY-MM'
            var m = v.match(/(\d{4})-(\d{1,2})-(\d{1,2})[ T](\d{1,2}):(\d{1,2})/);
            if (m) {
                return new Date(+m[1], +m[2] - 1, +m[3], +m[4], +m[5]);
            }
            m = v.match(/(\d{4})-(\d{1,2})-(\d{1,2})/);
            if (m) {
                return new Date(+m[1], +m[2] - 1, +m[3]);
            }
            m = v.match(/(\d{4})-(\d{1,2})/);
            if (m) {
                return new Date(+m[1], +m[2] - 1, 1);
            }
        }
        return new Date();
    }

    function open(opts) {
        init();
        opts = opts || {};
        // 与底部抽屉 / 区划滚轮互斥：先关闭其他浮层，避免多个抽屉/滚轮同时打开叠加
        if (window.TmsDrawer) {
            window.TmsDrawer.close();
        }
        if (window.TmsRegionPicker) {
            window.TmsRegionPicker.close();
        }
        currentOnConfirm = opts.onConfirm;
        $dp.querySelector('.dp-title').textContent = opts.title || '选择时间';

        var d = parseValue(opts.value);
        var minYear = opts.minYear || 2016;
        var maxYear = opts.maxYear || 2030;

        // 重置滚轮（按 mode 决定列：datetime=年月日时分 / date=年月日 / month=年月）
        currentMode = opts.mode || 'datetime';
        $body.innerHTML = '<div class="dp-center-line"></div>';
        cols = [ makeCol(range(minYear, maxYear), d.getFullYear()) ];
        if (currentMode !== 'year') {
            cols.push(makeCol(range(1, 12), d.getMonth() + 1));
        }
        if (currentMode === 'datetime' || currentMode === 'date') {
            cols.push(makeCol(range(1, 31), d.getDate()));
        }
        if (currentMode === 'datetime') {
            cols.push(makeCol(range(0, 23), d.getHours()));
            cols.push(makeCol(range(0, 59), d.getMinutes()));
        }
        for (var i = 0; i < cols.length; i++) {
            cols[i].el.scrollTop = cols[i].index * ITEM_H;
            highlight(cols[i]);
        }

        $mask.classList.add('open');
        $dp.classList.add('open');
    }

    function close() {
        if ($mask) {
            $mask.classList.remove('open');
        }
        if ($dp) {
            $dp.classList.remove('open');
        }
        currentOnConfirm = null;
    }

    function confirm() {
        var y = cols[0].values[cols[0].index];
        var str;
        if (currentMode === 'month') {
            str = y + '-' + pad(cols[1].values[cols[1].index]);
        } else if (currentMode === 'date') {
            str = y + '-' + pad(cols[1].values[cols[1].index]) + '-' + pad(cols[2].values[cols[2].index]);
        } else {
            str = y + '-' + pad(cols[1].values[cols[1].index]) + '-' + pad(cols[2].values[cols[2].index])
                + ' ' + pad(cols[3].values[cols[3].index]) + ':' + pad(cols[4].values[cols[4].index]);
        }
        var cb = currentOnConfirm;
        close();
        if (typeof cb === 'function') {
            cb(str);
        }
    }

    window.TmsDatepicker = {
        open: open,
        close: close
    };
})(window, document);
