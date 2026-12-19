// ============================================================
// 零壹TMS · 统一公共脚本（根目录 js/common.js）
// 内容：统一菜单数据 + 动态渲染侧边栏/顶部导航 + 智能助手浮动按钮（右下角） + 公共函数
// 用法：页面引用本文件后调用（引用路径按页面目录深度加 ../ 前缀）
//   renderSidebar({ active: '系统日志/更新日志.html', depth: 1 });
//   renderTopbar({ module: '系统日志', page: '更新日志' });
// 新增原型页面时：只需在 MENU_DATA 中登记菜单项，
// 并在新页面内调用一次 renderSidebar / renderTopbar 即可。
// ============================================================

// ========== 统一菜单数据（5 大分组，href 为相对项目根目录的路径） ==========
var MENU_DATA = [
    {
        icon: '🔧',
        label: '系统管理',
        children: [
            { icon: '⚙️', label: '系统参数', href: '系统设置/系统参数.html' },
            { icon: '📋', label: '菜单管理', href: '系统设置/菜单管理.html' },
            { icon: '📚', label: '数据字典', href: '系统设置/数据字典.html' },
            { icon: '📱', label: 'App管理', href: '系统设置/移动APP.html' },
            { icon: '📍', label: '地区管理', href: '系统设置/地区管理.html' },
            { icon: '📁', label: '文件管理', href: '系统设置/文件管理.html' },
            { icon: '🏢', label: '企业管理', href: '系统设置/企业管理.html' }
        ]
    },
    {
        icon: '📜',
        label: '系统日志',
        children: [
            { icon: '📝', label: '单据日志', href: '系统日志/单据日志.html' },
            { icon: '🖥️', label: '操作日志', href: '系统日志/操作日志.html' },
            { icon: '🚀', label: '更新日志', href: '系统日志/更新日志.html' },
            { icon: '🔐', label: '登录日志', href: '系统日志/登录日志.html' }
        ]
    },
    {
        icon: '📚',
        label: '业务资料',
        children: [
            { icon: '💰', label: '费用项目', href: '业务资料/费用项目.html' },
            { icon: '📋', label: '合同模板', href: '业务资料/合同模板.html' },
            { icon: '📄', label: '合同类型', href: '业务资料/合同类型.html' }
        ]
    },
    {
        icon: '🚚',
        label: '在途费用',
        children: [
            { icon: '💸', label: '费用科目', href: '在途费用/费用科目.html' }
        ]
    },
    {
        icon: '💼',
        label: '企业办公',
        children: [
            { icon: '🎯', label: '员工业绩', href: '企业办公/员工业绩.html' }
        ]
    },
    {
        icon: '🏢',
        label: '固定资产',
        children: [
            {
                icon: '📋',
                label: '基础数据',
                children: [
                    { icon: '🗂️', label: '分类管理', href: '固定资产/基础数据/分类管理.html' }
                ]
            }
        ]
    }
];

// 智能助手页面路径（相对管理端根目录），供右下角浮动按钮跳转与自身隐藏判断使用（侧边栏不登记此菜单分组）
var AI_ASSISTANT_PAGE = '智能助手/智能助手.html';

// ========== 公共函数 ==========

// 项目根目录相对前缀：从本脚本 src（如 ../js/common.js、../../js/common.js）推导出管理端根目录，
// 供退出登录等跨页跳转按相对路径使用
var COMMON_ROOT = (function () {
    var s = document.querySelector('script[src*="js/common.js"]');
    s = s ? s.getAttribute('src') : '';
    var m = s.match(/^(\.\.\/)+/);
    return m ? m[0] : './';
})();

// HTML 转义
function escapeHtml(str) {
    if (str === null || str === undefined) return '';
    return String(str).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;');
}

// Toast 全局提示（依赖页面中的 #toast 节点）
function showToast(msg, type = 'success') {
    const toast = document.getElementById('toast');
    if (!toast) return;
    toast.textContent = (type === 'success' ? '✓ ' : '✕ ') + msg;
    toast.className = 'toast show ' + type;
    clearTimeout(toast._timer);
    toast._timer = setTimeout(() => { toast.className = 'toast'; }, 2000);
}

// 分页渲染（依赖页面中的 currentPage / prevBtn / nextBtn / pageNumbers）
function renderPagination(total, totalPages) {
    prevBtn.disabled = currentPage <= 1;
    nextBtn.disabled = currentPage >= totalPages;

    const pages = [];
    const maxVisible = 5;
    let startPage = Math.max(1, currentPage - Math.floor(maxVisible / 2));
    let endPage = Math.min(totalPages, startPage + maxVisible - 1);
    if (endPage - startPage + 1 < maxVisible) startPage = Math.max(1, endPage - maxVisible + 1);

    if (startPage > 1) { pages.push(1); if (startPage > 2) pages.push('...'); }
    for (let i = startPage; i <= endPage; i++) pages.push(i);
    if (endPage < totalPages) { if (endPage < totalPages - 1) pages.push('...'); pages.push(totalPages); }

    pageNumbers.innerHTML = pages.map(p => {
        if (p === '...') return `<span style="color:#c9cdd4; padding:0 4px; font-size:13px;">···</span>`;
        const active = p === currentPage ? 'active' : '';
        return `<button class="page-nav-btn ${active}" data-page="${p}">${p}</button>`;
    }).join('');
}

// ========== 动态渲染侧边栏 ==========
// opts.active：当前页面相对项目根目录的路径（如 '系统日志/更新日志.html'）
// opts.depth ：当前页面所在目录深度（一级子目录=1，二级子目录=2）
function renderSidebar(opts) {
    opts = opts || {};
    const active = opts.active || '';
    const depth = opts.depth || 1;
    let prefix = '';
    for (let i = 0; i < depth; i++) prefix += '../';

    const aside = document.querySelector('aside.sidebar');
    if (!aside) return;

    // 收集节点子树内全部叶子 href（用于判断分组是否在 active 祖先链上）
    function collectHrefs(node, out) {
        if (node.href) out.push(node.href);
        (node.children || []).forEach(c => collectHrefs(c, out));
    }

    // 递归渲染节点：分组默认折叠，active 祖先链上的分组默认展开
    function renderNode(node) {
        let html = '';
        if (node.children && node.children.length) {
            const hrefs = [];
            collectHrefs(node, hrefs);
            const chainActive = hrefs.indexOf(active) !== -1;
            html += '<div class="menu-item" data-toggle>\n';
            html += '    <div class="item-left"><span>' + node.icon + '</span><span>' + node.label + '</span></div>\n';
            html += '    <span class="arrow">' + (chainActive ? '▼' : '▶') + '</span>\n';
            html += '</div>\n';
            html += '<div class="sub-menu"' + (chainActive ? '' : ' style="display: none;"') + '>\n';
            node.children.forEach(c => { html += renderNode(c); });
            html += '</div>\n';
        } else {
            const isActive = node.href === active;
            html += '<div class="menu-item' + (isActive ? ' active' : '') + '" data-href="' + prefix + node.href + '">\n';
            html += '    <div class="item-left"><span>' + node.icon + '</span><span>' + node.label + '</span></div>\n';
            html += '</div>\n';
        }
        return html;
    }

    let html = '<div class="sidebar-logo"><span class="logo-icon">零</span><span>零壹TMS</span></div>\n';
    html += '<nav class="sidebar-menu">\n';
    MENU_DATA.forEach(g => { html += renderNode(g); });
    html += '</nav>';
    aside.innerHTML = html;

    bindSidebarEvents();
    renderAiFab(active);
}

// ========== 智能助手浮动按钮（固定显示在页面右下角） ==========
function injectAiFabStyle() {
    if (document.getElementById('zy-ai-fab-style')) return;
    const style = document.createElement('style');
    style.id = 'zy-ai-fab-style';
    style.textContent = [
        '.zy-ai-fab{position:fixed;right:24px;bottom:24px;width:48px;height:48px;border-radius:50%;background:#1a68e8;color:#fff;border:none;display:flex;align-items:center;justify-content:center;font-size:20px;cursor:pointer;box-shadow:0 6px 20px rgba(26,104,232,.4);z-index:900;transition:all .15s;}',
        '.zy-ai-fab:hover{background:#1557c0;transform:translateY(-2px);}'
    ].join('\n');
    document.head.appendChild(style);
}

// 在智能助手页自身不显示，避免遮挡页面内容
function renderAiFab(active) {
    injectAiFabStyle();
    let btn = document.getElementById('zyAiFab');
    if (!btn) {
        btn = document.createElement('button');
        btn.id = 'zyAiFab';
        btn.type = 'button';
        btn.className = 'zy-ai-fab';
        btn.title = '智能助手';
        btn.textContent = '🤖';
        btn.addEventListener('click', function () {
            window.location.href = COMMON_ROOT + AI_ASSISTANT_PAGE;
        });
        document.body.appendChild(btn);
    }
    btn.style.display = (active === AI_ASSISTANT_PAGE) ? 'none' : '';
}

// 侧边栏交互：菜单项跳转 + 顶级分组手风琴（同级互斥，自动展开其内部嵌套子分组） + 嵌套子分组独立切换
function bindSidebarEvents() {
    document.querySelectorAll('.sidebar .menu-item[data-href]').forEach(function (item) {
        item.addEventListener('click', function () {
            window.location.href = item.getAttribute('data-href');
        });
    });

    const menu = document.querySelector('.sidebar-menu');
    if (!menu) return;

    const topToggles = Array.prototype.filter.call(menu.children, function (el) {
        return el.classList.contains('menu-item') && el.hasAttribute('data-toggle');
    });

    function setOpen(item, open) {
        const sub = item.nextElementSibling;
        if (!sub || !sub.classList.contains('sub-menu')) return;
        sub.style.display = open ? '' : 'none';
        const arrow = item.querySelector('.arrow');
        if (arrow) arrow.textContent = open ? '▼' : '▶';
    }

    function isOpen(item) {
        const sub = item.nextElementSibling;
        return !!(sub && sub.classList.contains('sub-menu') && sub.style.display !== 'none');
    }

    function innerToggles(item) {
        const sub = item.nextElementSibling;
        if (!sub || !sub.classList.contains('sub-menu')) return [];
        return Array.prototype.filter.call(sub.querySelectorAll('.menu-item[data-toggle]'), function (t) {
            return topToggles.indexOf(t) === -1;
        });
    }

    // 顶级分组点击：手风琴（展开当前、收起其他，并自动展开其内部嵌套子分组）
    topToggles.forEach(function (item) {
        item.addEventListener('click', function () {
            const willOpen = !isOpen(item);
            topToggles.forEach(function (o) { setOpen(o, false); });
            if (willOpen) {
                setOpen(item, true);
                innerToggles(item).forEach(function (t) { setOpen(t, true); });
            }
        });
    });

    // 嵌套子分组（如固定资产→基础数据）：仅切换自身
    document.querySelectorAll('.sidebar-menu .menu-item[data-toggle]').forEach(function (item) {
        if (topToggles.indexOf(item) !== -1) return;
        item.addEventListener('click', function () {
            setOpen(item, !isOpen(item));
        });
    });
}

// ========== 动态渲染顶部导航栏 ==========
// opts.module：面包屑模块名（如 '系统管理'）
// opts.page  ：面包屑页面名（如 '系统参数管理'）
// opts.showNewOrder：是否显示「+ 新建订单」按钮（默认 true）

// 顶部导航栏专属样式（下拉菜单 + 修改个人信息弹窗）
function injectTopbarStyle() {
    if (document.getElementById('zy-topbar-style')) return;
    const style = document.createElement('style');
    style.id = 'zy-topbar-style';
    style.textContent = [
        '.zy-user-wrap{position:relative;}',
        '.zy-user{display:flex;align-items:center;gap:8px;cursor:pointer;padding:4px 8px;border-radius:6px;user-select:none;}',
        '.zy-user:hover{background:#f2f3f5;}',
        '.zy-user-avatar{width:32px;height:32px;border-radius:50%;background:#22c55e;color:#fff;font-size:15px;font-weight:600;display:flex;align-items:center;justify-content:center;}',
        '.zy-user-name{font-size:14px;color:#1a68e8;font-weight:500;}',
        '.zy-user-dropdown{position:absolute;top:calc(100% + 6px);right:0;background:#fff;border-radius:8px;box-shadow:0 4px 20px rgba(0,0,0,0.15);padding:6px 0;min-width:120px;z-index:1000;display:none;}',
        '.zy-user-dropdown.show{display:block;}',
        '.zy-user-dropdown::before{content:"";position:absolute;top:-8px;left:0;right:0;height:8px;}',
        '.zy-user-dropdown-item{padding:10px 20px;font-size:14px;color:#1f2329;white-space:nowrap;cursor:pointer;}',
        '.zy-user-dropdown-item:hover{background:#f2f3f5;color:#1a68e8;}',
        '.zy-profile-overlay{position:fixed;inset:0;background:rgba(0,0,0,0.45);display:none;align-items:center;justify-content:center;z-index:2000;}',
        '.zy-profile-overlay.show{display:flex;}',
        '.zy-profile-card{background:#fff;border-radius:16px;width:460px;max-width:92vw;padding:28px 32px 24px;box-shadow:0 12px 48px rgba(0,0,0,0.2);}',
        '.zy-profile-title{font-size:22px;font-weight:700;color:#1f2329;padding-bottom:16px;border-bottom:1px solid #e8eaec;margin-bottom:20px;}',
        '.zy-profile-label{display:block;font-size:15px;color:#3d4a63;font-weight:500;margin-bottom:8px;}',
        '.zy-profile-input{width:100%;border:1px solid #d9d9d9;border-radius:10px;padding:10px 14px;font-size:15px;color:#1f2329;outline:none;box-sizing:border-box;transition:border-color .15s;}',
        '.zy-profile-input:focus{border-color:#1a68e8;}',
        '.zy-profile-group{margin-bottom:18px;}',
        '.zy-profile-radio-row{display:flex;gap:28px;}',
        '.zy-profile-radio{display:inline-flex;align-items:center;gap:8px;font-size:15px;color:#1f2329;cursor:pointer;}',
        '.zy-profile-radio input{width:18px;height:18px;accent-color:#1a68e8;cursor:pointer;}',
        '.zy-profile-code-row{display:flex;gap:12px;align-items:stretch;}',
        '.zy-profile-code-row .zy-profile-input{flex:1;}',
        '.zy-code-btn{border:1px solid #bcd3fb;background:#eef4ff;color:#1a68e8;border-radius:10px;padding:0 16px;font-size:14px;cursor:pointer;white-space:nowrap;transition:all .15s;}',
        '.zy-code-btn:hover{background:#e0ecff;}',
        '.zy-code-btn:disabled{color:#86909c;border-color:#e5e6eb;background:#f5f6f7;cursor:not-allowed;}',
        '.zy-profile-hint{display:flex;align-items:center;gap:4px;font-size:12px;color:#86909c;margin-top:8px;}',
        '.zy-profile-footer{display:flex;justify-content:flex-end;gap:12px;margin-top:24px;}',
        '.zy-btn-pill{border-radius:999px;padding:10px 26px;font-size:15px;cursor:pointer;transition:all .15s;}',
        '.zy-btn-pill-outline{background:#fff;border:1px solid #d9d9d9;color:#4e5969;}',
        '.zy-btn-pill-outline:hover{border-color:#1a68e8;color:#1a68e8;}',
        '.zy-btn-pill-primary{background:#2d7aff;border:none;color:#fff;font-weight:500;box-shadow:0 4px 14px rgba(45,122,255,.35);}',
        '.zy-btn-pill-primary:hover{background:#1a68e8;}',
        '.zy-pwd-card{width:520px;}',
        '.zy-pwd-head{display:flex;align-items:center;justify-content:space-between;margin-bottom:24px;}',
        '.zy-pwd-head .zy-profile-title{padding-bottom:0;border-bottom:none;margin-bottom:0;}',
        '.zy-pwd-close{border:none;background:none;font-size:18px;color:#86909c;cursor:pointer;line-height:1;padding:4px;}',
        '.zy-pwd-close:hover{color:#1f2329;}',
        '.zy-pwd-row{display:flex;align-items:center;margin-bottom:22px;}',
        '.zy-pwd-label{width:100px;text-align:right;font-size:14px;color:#1f2329;flex-shrink:0;}',
        '.zy-pwd-label .required-star,.required-star{color:#f53f3f;margin-right:2px;}',
        '.zy-pwd-row .zy-profile-input{flex:1;width:auto;}',
        '.zy-confirm-card{width:360px;padding:24px;}',
        '.zy-confirm-body{display:flex;gap:14px;align-items:flex-start;}',
        '.zy-confirm-icon{width:40px;height:40px;flex-shrink:0;border-radius:50%;background:#fff7e8;color:#ff7d00;display:flex;align-items:center;justify-content:center;font-size:20px;}',
        '.zy-confirm-title{font-size:16px;font-weight:600;color:#1f2329;margin-bottom:6px;}',
        '.zy-confirm-text{font-size:13px;color:#4e5969;line-height:1.6;}',
        '.zy-confirm-actions{display:flex;justify-content:flex-end;gap:10px;margin-top:20px;}'
    ].join('\n');
    document.head.appendChild(style);
}

// 当前登录用户信息（个人信息 Mock）
var CURRENT_USER = { name: '张明', gender: '男', phone: '13812345678' };

// 手机号按 3-4-4 分段展示
function formatPhone(phone) {
    const d = String(phone).replace(/\D/g, '');
    if (d.length === 11) return d.slice(0, 3) + ' ' + d.slice(3, 7) + ' ' + d.slice(7);
    return d;
}

function renderTopbar(opts) {
    opts = opts || {};
    const header = document.querySelector('header.top-header');
    if (!header) return;
    const moduleName = opts.module || '';
    const pageName = opts.page || '';
    const showNewOrder = opts.showNewOrder !== false;

    injectTopbarStyle();

    header.innerHTML =
        '<div class="header-left">'
        + '<div class="header-icon">☰</div>'
        + '<div class="header-icon">🏠</div>'
        + '<div class="breadcrumb">'
        + '<span class="home">' + moduleName + '</span>'
        + '<span class="current">' + pageName + ' <span class="close-tab">✕</span></span>'
        + '</div>'
        + '<div class="header-icon">⊞</div>'
        + '</div>'
        + '<div class="header-right">'
        + '<div class="search-box"><span class="search-icon">🔍</span><input type="text" placeholder="请输入" id="globalSearch"></div>'
        + '<button class="btn-header btn-header-primary">+ 快速新建</button>'
        + (showNewOrder ? '<button class="btn-header btn-header-outline">+ 新建订单</button>' : '')
        + '<div class="header-icon header-badge" data-count="5">🔔</div>'
        + '<div class="zy-user-wrap">'
        + '<div class="zy-user" id="zyUserEntry"><span class="zy-user-avatar">管</span><span class="zy-user-name">管理员</span></div>'
        + '<div class="zy-user-dropdown" id="zyUserDropdown">'
        + '<div class="zy-user-dropdown-item" data-user-action="refresh">刷新权限</div>'
        + '<div class="zy-user-dropdown-item" data-user-action="profile">个人信息</div>'
        + '<div class="zy-user-dropdown-item" data-user-action="password">修改密码</div>'
        + '<div class="zy-user-dropdown-item" data-user-action="logout">退出登录</div>'
        + '</div>'
        + '</div>'
        + '<div class="header-icon">❓</div>'
        + '</div>';

    bindTopbarUserEvents();
}

// ========== 顶部导航栏「当前用户」下拉菜单与个人信息 ==========
function bindTopbarUserEvents() {
    const entry = document.getElementById('zyUserEntry');
    const dropdown = document.getElementById('zyUserDropdown');
    if (!entry || !dropdown) return;

    // 点击展开/收起下拉菜单
    entry.addEventListener('click', function (e) {
        e.stopPropagation();
        dropdown.classList.toggle('show');
    });

    // 点击页面其他区域关闭下拉
    document.addEventListener('click', function () {
        dropdown.classList.remove('show');
    });

    dropdown.addEventListener('click', function (e) {
        const item = e.target.closest('[data-user-action]');
        if (!item) return;
        dropdown.classList.remove('show');
        const action = item.getAttribute('data-user-action');
        if (action === 'profile') openProfileModal();
        else if (action === 'refresh') showToast('权限刷新成功', 'success');
        else if (action === 'password') openPasswordModal();
        else if (action === 'logout') openLogoutConfirm();
    });
}

// 打开「修改个人信息」弹窗
function openProfileModal() {
    let overlay = document.getElementById('zyProfileModal');
    if (!overlay) {
        overlay = document.createElement('div');
        overlay.className = 'zy-profile-overlay';
        overlay.id = 'zyProfileModal';
        overlay.innerHTML =
            '<div class="zy-profile-card">'
            + '<div class="zy-pwd-head">'
            + '<div class="zy-profile-title">修改个人信息</div>'
            + '<button type="button" class="zy-pwd-close" id="zyProfileX">✕</button>'
            + '</div>'
            + '<div class="zy-profile-group">'
            + '<label class="zy-profile-label">员工名称</label>'
            + '<input type="text" class="zy-profile-input" id="zyProfileName" placeholder="请输入员工名称">'
            + '</div>'
            + '<div class="zy-profile-group">'
            + '<label class="zy-profile-label">性别</label>'
            + '<div class="zy-profile-radio-row">'
            + '<label class="zy-profile-radio"><input type="radio" name="zyProfileGender" value="男">男</label>'
            + '<label class="zy-profile-radio"><input type="radio" name="zyProfileGender" value="女">女</label>'
            + '<label class="zy-profile-radio"><input type="radio" name="zyProfileGender" value="其他">其他</label>'
            + '</div>'
            + '</div>'
            + '<div class="zy-profile-group">'
            + '<label class="zy-profile-label">手机号码</label>'
            + '<input type="text" class="zy-profile-input" id="zyProfilePhone" maxlength="13" placeholder="请输入手机号码">'
            + '<label class="zy-profile-label" style="margin-top:12px;">验证码</label>'
            + '<div class="zy-profile-code-row">'
            + '<input type="text" class="zy-profile-input" id="zyProfileCode" maxlength="6" placeholder="请输入短信验证码">'
            + '<button type="button" class="zy-code-btn" id="zyCodeBtn">获取验证码</button>'
            + '</div>'
            + '<div class="zy-profile-hint">🔒 修改手机号需短信验证，验证码将发送至新号码</div>'
            + '</div>'
            + '<div class="zy-profile-footer">'
            + '<button type="button" class="zy-btn-pill zy-btn-pill-outline" id="zyProfileCancel">取消</button>'
            + '<button type="button" class="zy-btn-pill zy-btn-pill-primary" id="zyProfileSave">确认修改</button>'
            + '</div>'
            + '</div>';
        document.body.appendChild(overlay);
        bindProfileModalEvents(overlay);
    }

    // 用当前用户信息填充表单
    document.getElementById('zyProfileName').value = CURRENT_USER.name;
    document.querySelectorAll('input[name="zyProfileGender"]').forEach(function (r) {
        r.checked = r.value === CURRENT_USER.gender;
    });
    const phoneInput = document.getElementById('zyProfilePhone');
    phoneInput.value = formatPhone(CURRENT_USER.phone);
    document.getElementById('zyProfileCode').value = '123456';

    overlay.classList.add('show');
    document.body.style.overflow = 'hidden';
}

function closeProfileModal() {
    const overlay = document.getElementById('zyProfileModal');
    if (overlay) overlay.classList.remove('show');
    document.body.style.overflow = '';
}

function bindProfileModalEvents(overlay) {
    const phoneInput = document.getElementById('zyProfilePhone');
    const codeBtn = document.getElementById('zyCodeBtn');

    // 手机号仅允许数字，并按 3-4-4 分段展示
    phoneInput.addEventListener('input', function () {
        let d = phoneInput.value.replace(/\D/g, '').slice(0, 11);
        phoneInput.value = formatPhone(d);
    });

    // 获取验证码：60 秒倒计时
    let codeTimer = null;
    codeBtn.addEventListener('click', function () {
        const d = phoneInput.value.replace(/\D/g, '');
        if (d.length !== 11) { showToast('请输入正确的11位手机号', 'error'); return; }
        if (codeTimer) return;
        let sec = 60;
        codeBtn.disabled = true;
        codeBtn.textContent = sec + ' 秒后重发';
        showToast('验证码已发送', 'success');
        codeTimer = setInterval(function () {
            sec--;
            if (sec <= 0) {
                clearInterval(codeTimer);
                codeTimer = null;
                codeBtn.disabled = false;
                codeBtn.textContent = '获取验证码';
            } else {
                codeBtn.textContent = sec + ' 秒后重发';
            }
        }, 1000);
    });

    // 确认修改
    document.getElementById('zyProfileSave').addEventListener('click', function () {
        const name = document.getElementById('zyProfileName').value.trim();
        const d = phoneInput.value.replace(/\D/g, '');
        const code = document.getElementById('zyProfileCode').value.trim();
        const genderEl = document.querySelector('input[name="zyProfileGender"]:checked');

        if (!name) { showToast('请输入员工名称', 'error'); return; }
        if (!genderEl) { showToast('请选择性别', 'error'); return; }
        if (d.length !== 11) { showToast('请输入正确的11位手机号', 'error'); return; }
        if (d !== CURRENT_USER.phone && code.length !== 6) { showToast('请输入6位短信验证码', 'error'); return; }

        CURRENT_USER.name = name;
        CURRENT_USER.gender = genderEl.value;
        CURRENT_USER.phone = d;
        closeProfileModal();
        showToast('个人信息修改成功', 'success');
    });

    document.getElementById('zyProfileCancel').addEventListener('click', closeProfileModal);
    document.getElementById('zyProfileX').addEventListener('click', closeProfileModal);
}

// ========== 修改密码弹窗 ==========
function openPasswordModal() {
    let overlay = document.getElementById('zyPasswordModal');
    if (!overlay) {
        overlay = document.createElement('div');
        overlay.className = 'zy-profile-overlay';
        overlay.id = 'zyPasswordModal';
        overlay.innerHTML =
            '<div class="zy-profile-card zy-pwd-card">'
            + '<div class="zy-pwd-head">'
            + '<div class="zy-profile-title">修改密码</div>'
            + '<button type="button" class="zy-pwd-close" id="zyPwdX">✕</button>'
            + '</div>'
            + '<div class="zy-pwd-row">'
            + '<label class="zy-pwd-label"><span class="required-star">*</span>原密码：</label>'
            + '<input type="password" class="zy-profile-input" id="zyPwdOld" placeholder="请输入原密码">'
            + '</div>'
            + '<div class="zy-pwd-row">'
            + '<label class="zy-pwd-label"><span class="required-star">*</span>新密码：</label>'
            + '<input type="password" class="zy-profile-input" id="zyPwdNew" placeholder="请输入新密码">'
            + '</div>'
            + '<div class="zy-pwd-row">'
            + '<label class="zy-pwd-label"><span class="required-star">*</span>确认密码：</label>'
            + '<input type="password" class="zy-profile-input" id="zyPwdConfirm" placeholder="请输入确认密码">'
            + '</div>'
            + '<div class="zy-profile-footer">'
            + '<button type="button" class="zy-btn-pill zy-btn-pill-outline" id="zyPwdCancel">取消</button>'
            + '<button type="button" class="zy-btn-pill zy-btn-pill-primary" id="zyPwdSave">确认</button>'
            + '</div>'
            + '</div>';
        document.body.appendChild(overlay);
        bindPasswordModalEvents(overlay);
    }

    // 每次打开清空表单
    document.getElementById('zyPwdOld').value = '';
    document.getElementById('zyPwdNew').value = '';
    document.getElementById('zyPwdConfirm').value = '';

    overlay.classList.add('show');
    document.body.style.overflow = 'hidden';
}

function closePasswordModal() {
    const overlay = document.getElementById('zyPasswordModal');
    if (overlay) overlay.classList.remove('show');
    document.body.style.overflow = '';
}

function bindPasswordModalEvents(overlay) {
    // 确认：逐项校验后提交
    document.getElementById('zyPwdSave').addEventListener('click', function () {
        const oldPwd = document.getElementById('zyPwdOld').value;
        const newPwd = document.getElementById('zyPwdNew').value;
        const confirmPwd = document.getElementById('zyPwdConfirm').value;

        if (!oldPwd) { showToast('请输入原密码', 'error'); return; }
        if (!newPwd) { showToast('请输入新密码', 'error'); return; }
        if (newPwd.length < 6) { showToast('新密码长度不能少于6位', 'error'); return; }
        if (newPwd === oldPwd) { showToast('新密码不能与原密码相同', 'error'); return; }
        if (!confirmPwd) { showToast('请输入确认密码', 'error'); return; }
        if (confirmPwd !== newPwd) { showToast('两次输入的密码不一致', 'error'); return; }

        closePasswordModal();
        showToast('密码修改成功', 'success');
    });

    document.getElementById('zyPwdCancel').addEventListener('click', closePasswordModal);
    document.getElementById('zyPwdX').addEventListener('click', closePasswordModal);
}

// ========== 退出登录确认弹窗 ==========
function openLogoutConfirm() {
    let overlay = document.getElementById('zyLogoutConfirm');
    if (!overlay) {
        overlay = document.createElement('div');
        overlay.className = 'zy-profile-overlay';
        overlay.id = 'zyLogoutConfirm';
        overlay.innerHTML =
            '<div class="zy-profile-card zy-confirm-card">'
            + '<div class="zy-confirm-body">'
            + '<div class="zy-confirm-icon">⚠️</div>'
            + '<div>'
            + '<div class="zy-confirm-title">退出登录</div>'
            + '<div class="zy-confirm-text">确定要退出当前账号吗？</div>'
            + '</div>'
            + '</div>'
            + '<div class="zy-confirm-actions">'
            + '<button type="button" class="zy-btn-pill zy-btn-pill-outline" id="zyLogoutCancel">取消</button>'
            + '<button type="button" class="zy-btn-pill zy-btn-pill-primary" id="zyLogoutOk">确定</button>'
            + '</div>'
            + '</div>';
        document.body.appendChild(overlay);

        document.getElementById('zyLogoutCancel').addEventListener('click', closeLogoutConfirm);
        document.getElementById('zyLogoutOk').addEventListener('click', function () {
            closeLogoutConfirm();
            showToast('已退出登录', 'success');
            // 跳转回登录页
            setTimeout(function () {
                window.location.href = COMMON_ROOT + 'login.html';
            }, 800);
        });
    }

    overlay.classList.add('show');
}

function closeLogoutConfirm() {
    const overlay = document.getElementById('zyLogoutConfirm');
    if (overlay) overlay.classList.remove('show');
}
