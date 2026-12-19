/* ==================================================================
 * 移动端省 / 市 / 区三级联动滚轮选择器
 * 用法：
 *   TmsRegionPicker.open({
 *       value: '河南省 洛阳市 新安县',   // 初始值（空格分隔），可选
 *       title: '选择地区',                // 标题，可选（缺省为空，与线上一致）
 *       onConfirm: function (str) { ... } // 确认回调，str = '省 市 区'
 *   })
 *   TmsRegionPicker.close()
 *   TmsRegionPicker.setData(obj)          // 覆盖内置省市区数据，可选
 * 依赖：页面存在 .page 容器（position: relative），首次 open 时自动注入 DOM
 * 样式：css/regionpicker.css
 * 级联：选省 → 刷新市列 + 区列；选市 → 刷新区列；区列变化不触发下级
 * ================================================================== */
(function (window, document) {
    'use strict';

    var ITEM_H = 40;
    var $mask, $rp, $body, currentOnConfirm;
    var initialized = false;
    var provCol, cityCol, distCol; // { el, values, index, timer, level }

    // ==================== 内置省市区数据（原型 mock，尽量贴近真实） ====================
    var regionData = {
        '河南省': {
            '郑州市': ['中原区', '二七区', '管城回族区', '金水区', '上街区', '巩义市'],
            '洛阳市': ['新安县', '嵩县', '涧西区', '老城区', '孟津区', '偃师区'],
            '三门峡市': ['湖滨区', '渑池县', '陕州区', '卢氏县', '义马市'],
            '漯河市': ['源汇区', '郾城区', '召陵区', '舞阳县', '临颍县']
        },
        '广东省': {
            '深圳市': ['福田区', '罗湖区', '南山区', '宝安区', '龙岗区', '盐田区'],
            '广州市': ['天河区', '越秀区', '海珠区', '荔湾区', '白云区', '番禺区'],
            '东莞市': ['莞城街道', '南城街道', '东城街道', '万江街道', '石碣镇']
        },
        '内蒙古自治区': {
            '呼和浩特市': ['新城区', '回民区', '玉泉区', '赛罕区', '土默特左旗'],
            '包头市': ['昆都仑区', '青山区', '东河区', '九原区', '石拐区']
        },
        '陕西省': {
            '西安市': ['莲湖区', '碑林区', '新城区', '雁塔区', '未央区', '灞桥区'],
            '咸阳市': ['秦都区', '渭城区', '杨陵区', '三原县', '泾阳县']
        }
    };

    // ==================== DOM 注入 ====================
    function init() {
        if (initialized) {
            return;
        }
        var container = document.querySelector('.page') || document.body;

        $mask = document.createElement('div');
        $mask.className = 'rp-mask';

        $rp = document.createElement('div');
        $rp.className = 'rp';
        $rp.innerHTML =
            '<div class="rp-head">'
            + '<button class="rp-cancel" type="button">取消</button>'
            + '<span class="rp-title"></span>'
            + '<button class="rp-confirm" type="button">确定</button>'
            + '</div>'
            + '<div class="rp-body"><div class="rp-center-line"></div></div>';

        container.appendChild($mask);
        container.appendChild($rp);

        $body = $rp.querySelector('.rp-body');

        $mask.addEventListener('click', close);
        $rp.querySelector('.rp-cancel').addEventListener('click', close);
        $rp.querySelector('.rp-confirm').addEventListener('click', confirm);

        initialized = true;
    }

    // ==================== 列工具 ====================
    function makeCol(level) {
        var el = document.createElement('div');
        el.className = 'rp-col';
        el.setAttribute('data-level', level);
        $body.appendChild(el);
        var col = { el: el, values: [], index: 0, timer: null, level: level };
        el.addEventListener('scroll', function () {
            onScroll(col);
        });
        return col;
    }

    function fillCol(col, values, selectedIndex) {
        col.values = values;
        col.index = selectedIndex > 0 && selectedIndex < values.length ? selectedIndex : 0;
        var html = '<div class="rp-col-pad"></div>';
        for (var i = 0; i < values.length; i++) {
            html += '<div class="rp-item">' + values[i] + '</div>';
        }
        html += '<div class="rp-col-pad"></div>';
        col.el.innerHTML = html;
        col.el.scrollTop = col.index * ITEM_H;
        highlight(col);
    }

    function highlight(col) {
        var items = col.el.querySelectorAll('.rp-item');
        for (var i = 0; i < items.length; i++) {
            if (i === col.index) {
                items[i].classList.add('selected');
            } else {
                items[i].classList.remove('selected');
            }
        }
    }

    // ==================== 级联逻辑 ====================
    function onScroll(col) {
        var idx = Math.round(col.el.scrollTop / ITEM_H);
        idx = Math.max(0, Math.min(col.values.length - 1, idx));
        // 索引未变化：仅吸附，不触发级联（避免程序化 scrollTop 复位造成回环）
        if (idx === col.index) {
            return;
        }
        col.index = idx;
        highlight(col);
        if (col.timer) {
            clearTimeout(col.timer);
        }
        col.timer = setTimeout(function () {
            col.el.scrollTop = col.index * ITEM_H;
        }, 120);

        if (col.level === 0) {
            onProvinceChange();
        } else if (col.level === 1) {
            onCityChange();
        }
    }

    function onProvinceChange() {
        var prov = provCol.values[provCol.index];
        var cities = Object.keys(regionData[prov] || {});
        fillCol(cityCol, cities, 0);
        onCityChange();
    }

    function onCityChange() {
        var prov = provCol.values[provCol.index];
        var city = cityCol.values[cityCol.index];
        var dists = (regionData[prov] && regionData[prov][city]) || [];
        fillCol(distCol, dists, 0);
    }

    // ==================== 初始值解析：'省 市 区' ====================
    function parseValue(v) {
        var res = { prov: 0, city: 0, dist: 0 };
        if (typeof v !== 'string' || !v) {
            return res;
        }
        var parts = v.trim().split(/\s+/);
        var provs = Object.keys(regionData);
        if (parts[0] && provs.indexOf(parts[0]) >= 0) {
            res.prov = provs.indexOf(parts[0]);
        }
        var cities = Object.keys(regionData[provs[res.prov]] || {});
        if (parts[1] && cities.indexOf(parts[1]) >= 0) {
            res.city = cities.indexOf(parts[1]);
        }
        var dists = (regionData[provs[res.prov]] && regionData[provs[res.prov]][cities[res.city]]) || [];
        if (parts[2] && dists.indexOf(parts[2]) >= 0) {
            res.dist = dists.indexOf(parts[2]);
        }
        return res;
    }

    // ==================== 打开 / 关闭 / 确认 ====================
    function open(opts) {
        init();
        opts = opts || {};
        // 与其他浮层互斥：先关闭抽屉与日期滚轮，避免多个浮层叠加
        if (window.TmsDrawer) {
            window.TmsDrawer.close();
        }
        if (window.TmsDatepicker) {
            window.TmsDatepicker.close();
        }
        currentOnConfirm = opts.onConfirm;
        $rp.querySelector('.rp-title').textContent = opts.title || '';

        var sel = parseValue(opts.value);
        var provs = Object.keys(regionData);

        // 重建三列
        $body.innerHTML = '<div class="rp-center-line"></div>';
        provCol = makeCol(0);
        cityCol = makeCol(1);
        distCol = makeCol(2);

        var cities = Object.keys(regionData[provs[sel.prov]] || {});
        var dists = (regionData[provs[sel.prov]] && regionData[provs[sel.prov]][cities[sel.city]]) || [];

        fillCol(provCol, provs, sel.prov);
        fillCol(cityCol, cities, sel.city);
        fillCol(distCol, dists, sel.dist);

        $mask.classList.add('open');
        $rp.classList.add('open');
    }

    function close() {
        if ($mask) {
            $mask.classList.remove('open');
        }
        if ($rp) {
            $rp.classList.remove('open');
        }
        currentOnConfirm = null;
    }

    function confirm() {
        var prov = provCol.values[provCol.index] || '';
        var city = cityCol.values[cityCol.index] || '';
        var dist = distCol.values[distCol.index] || '';
        var str = (prov + ' ' + city + ' ' + dist).replace(/\s+/g, ' ').trim();
        var cb = currentOnConfirm;
        close();
        if (typeof cb === 'function') {
            cb(str);
        }
    }

    window.TmsRegionPicker = {
        open: open,
        close: close,
        setData: function (obj) {
            if (obj) {
                regionData = obj;
            }
        }
    };
})(window, document);
