/* ==================================================================
 * 移动端智能助手浮动气泡按钮
 * 用法：页面 <head> 引入 css/aifab.css、页尾引入 js/aifab.js 即自动出现
 *      （脚本默认在 DOMContentLoaded 时注入，也可手动调用 TmsAiFab.render()）
 * 依赖：调用方页面存在 .page 容器（position: relative），气泡注入其内并悬浮在底部 Tab 上方
 * 说明：智能助手为跨角色公共页 pages/common/ai-assistant.html，
 *       角色按页面所在目录 pages/driver|platform 推断；
 *       file:// 协议下不使用 URL Query String，角色写入 sessionStorage（tms_ai_role）
 * ================================================================== */
(function (window, document) {
    'use strict';

    var ROLE_KEY = 'tms_ai_role';
    var ICON = '<svg viewBox="0 0 24 24" fill="none" stroke="#fff" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round">'
        + '<rect x="4" y="8" width="16" height="11" rx="3"/>'
        + '<path d="M12 8V4M9 4h6M2 12v3M22 12v3"/>'
        + '<circle cx="9.5" cy="13.5" r="1" fill="#fff" stroke="none"/>'
        + '<circle cx="14.5" cy="13.5" r="1" fill="#fff" stroke="none"/>'
        + '</svg>';

    // 当前端：平台端页面在 pages/platform/ 下，其余按司机端处理
    function currentRole() {
        return /\/pages\/platform\//.test(window.location.pathname) ? 'platform' : 'driver';
    }

    // 由页面地址推算公共页地址，避免依赖各页面的相对层级
    function assistantUrl() {
        var p = window.location.pathname;
        var i = p.indexOf('/pages/');
        if (i >= 0) {
            return p.slice(0, i) + '/pages/common/ai-assistant.html';
        }
        return '../../common/ai-assistant.html';
    }

    function render() {
        if (document.querySelector('.ai-fab')) {
            return;
        }
        var container = document.querySelector('.page') || document.body;

        var fab = document.createElement('button');
        fab.type = 'button';
        fab.className = 'ai-fab';
        fab.title = '智能助手';
        fab.setAttribute('aria-label', '智能助手');
        fab.innerHTML = ICON;

        fab.addEventListener('click', function () {
            try {
                window.sessionStorage.setItem(ROLE_KEY, currentRole());
            } catch (e) { /* ignore */ }
            window.location.href = assistantUrl();
        });

        container.appendChild(fab);
    }

    if (document.readyState === 'loading') {
        document.addEventListener('DOMContentLoaded', render);
    } else {
        render();
    }

    window.TmsAiFab = {
        render: render,
        role: currentRole
    };
})(window, document);
