/* ==================================================================
 * 移动端通用底部抽屉组件
 * 用法：
 *   TmsDrawer.register(field, { title, options })   // 注册字段配置
 *   TmsDrawer.open(field, function(value) { ... })  // 打开并回调选中值
 *   TmsDrawer.close()                               // 主动关闭
 * 依赖：页面存在 .page 容器（position: relative），首次 open 时自动注入 DOM
 * 样式：css/drawer.css
 * ================================================================== */
(function (window, document) {
    'use strict';

    var configs = {};
    var currentField = null;
    var currentCallback = null;
    var $mask, $drawer, $title, $body;
    var initialized = false;

    function init() {
        if (initialized) {
            return;
        }
        var container = document.querySelector('.page') || document.body;

        $mask = document.createElement('div');
        $mask.className = 'drawer-mask';

        $drawer = document.createElement('div');
        $drawer.className = 'drawer';
        $drawer.innerHTML =
            '<div class="drawer-head">'
            + '<span class="drawer-title"></span>'
            + '<button class="drawer-close" type="button">×</button>'
            + '</div>'
            + '<div class="drawer-body"></div>';

        container.appendChild($mask);
        container.appendChild($drawer);

        $title = $drawer.querySelector('.drawer-title');
        $body = $drawer.querySelector('.drawer-body');

        $drawer.querySelector('.drawer-close').addEventListener('click', close);
        $mask.addEventListener('click', close);
        $body.addEventListener('click', onOptionClick);

        initialized = true;
    }

    function onOptionClick(e) {
        var opt = e.target.closest('.drawer-option');
        if (!opt) {
            return;
        }
        var value = opt.getAttribute('data-value');
        var cb = currentCallback;
        close();
        if (typeof cb === 'function') {
            cb(value);
        }
    }

    function renderOptions(options) {
        var html = '';
        for (var i = 0; i < options.length; i++) {
            var name = String(options[i]);
            html += '<div class="drawer-option" data-value="' + name + '">' + name + '</div>';
        }
        $body.innerHTML = html;
    }

    function close() {
        if ($mask) {
            $mask.classList.remove('open');
        }
        if ($drawer) {
            $drawer.classList.remove('open');
        }
        currentField = null;
        currentCallback = null;
    }

    var TmsDrawer = {
        register: function (field, cfg) {
            configs[field] = cfg;
        },
        open: function (field, onSelect) {
            init();
            var cfg = configs[field];
            if (!cfg) {
                return;
            }
            // 与日期滚轮 / 区划滚轮互斥：先关闭其他浮层，避免多个抽屉/滚轮同时打开叠加
            if (window.TmsDatepicker) {
                window.TmsDatepicker.close();
            }
            if (window.TmsRegionPicker) {
                window.TmsRegionPicker.close();
            }
            currentField = field;
            currentCallback = onSelect;
            $title.textContent = cfg.title || '请选择';
            renderOptions(cfg.options || []);
            $mask.classList.add('open');
            $drawer.classList.add('open');
        },
        close: close,
        current: function () {
            return currentField;
        }
    };

    // ==================== 预注册公共字段 ====================
    // 与项目内其他 mock 保持一致：调度员与订单列表 mock 同名
    TmsDrawer.register('dispatcher', {
        title: '请选择',
        options: ['刁杜', '李明']
    });
    TmsDrawer.register('transportType', {
        title: '请选择运输类型',
        options: ['集装箱运输', '普货运输']
    });
    TmsDrawer.register('businessType', {
        title: '请选择',
        options: ['长途去程', '长途回程', '去程短驳', '回程短驳', '省内业务', '市内短驳']
    });
    TmsDrawer.register('containerType', {
        title: '请选择',
        options: ['40HC', '45RF']
    });
    TmsDrawer.register('region', {
        title: '请选择',
        options: ['郑州地区', '开封地区', '洛阳地区', '平顶山地区', '叶县地区', '深圳地区', '西安地区']
    });
    TmsDrawer.register('goodsUnit', {
        title: '请选择',
        options: ['车', '箱', '件', '吨', '个', '立方']
    });

    // 分配（派车）页字段
    TmsDrawer.register('settle', {
        title: '请选择结算方式',
        options: ['到付', '现付', '提付', '月结', '回单贷']
    });
    TmsDrawer.register('transMode', {
        title: '请选择运输方式',
        options: ['长途', '短途', '干线', '城配']
    });
    TmsDrawer.register('fleet', {
        title: '请选择车队',
        options: ['一车队', '二车队', '三车队', '外协车队']
    });
    TmsDrawer.register('driver', {
        title: '请选择司机',
        options: ['张伟', '王强', '刘洋', '陈刚', '赵磊']
    });
    TmsDrawer.register('vehicle', {
        title: '请选择车辆',
        options: ['豫A·88888', '豫A·66666', '陕A·12345', '粤B·99999']
    });

    window.TmsDrawer = TmsDrawer;
})(window, document);
