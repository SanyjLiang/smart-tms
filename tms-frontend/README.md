# 🚀 `tms-frontend`

✨ 下面说明能够帮助你在基于 Vite 构建工具的环境下开发 `Vue3`。

## 💻 `IDE`设置要求

🛠️ [VSCode](https://code.visualstudio.com/) + [Volar](https://marketplace.visualstudio.com/items?itemName=Vue.volar)（需要禁用 `Vetur`）。

## 🌐 推荐浏览器配置

- 🧭 基于 Chromium 的浏览器（Chrome、Edge、Brave 等）
  - 🔎 [Vue.js devtools](https://chromewebstore.google.com/detail/vuejs-devtools/nhdogjmejiglipccpnnnanhbledajbpd)
  - 🧪 [在 Chrome 开发者工具中开启**自定义对象格式化程序**](http://bit.ly/object-formatters)
- 🦊 Firefox 浏览器
  - 🔎 [Vue.js devtools](https://addons.mozilla.org/en-US/firefox/addon/vue-js-devtools/)
  - 🧪 [在 Firefox 开发者工具中开启**自定义对象格式化程序**](https://fxdx.dev/firefox-devtools-custom-object-formatters/)

## 🧩 在TS中支持 `.vue` 导入的类型

📌 默认情况下，TypeScript 无法处理 `.vue` 导入的类型信息，因此我们使用 `vue-tsc` 替代 `tsc` 命令行工具进行类型检查。在编辑器环境中，我们需要通过 [Volar](https://marketplace.visualstudio.com/items?itemName=Vue.volar) 插件来让 TypeScript 语言服务识别 `.vue` 文件的类型。

## ⚙️ 自定配置选项

📚 详情请参阅：[`Vite Configuration Reference`](https://vitejs.dev/config/).

## 📦 项目设置

📥 安装依赖，使用下面的命令行安装：

```sh
pnpm install
```

### 🔥 开发时：编译并以热加载的方式启动项目

```sh
pnpm dev
```

### 运输业务联调

在 `.env.development.local` 设置 `TMS_DEV_API_TARGET` 为项目网关地址，并设置
`VITE_USE_MOCK=false` 以使用真实登录和路线查询。运输路线、合同管理和到期证件使用网关
下的 `/route`、`/contract` 和 `/certificate` 接口。合同新建还需要合同类型、
合同模板、人员选择和附件服务可用。

网货订单和网货运单接入独立网货平台。在开发或生产环境对应的 Vite 环境文件中分别设置
`VITE_NETWORK_FREIGHT_ORDER_URL` 和 `VITE_NETWORK_FREIGHT_WAYBILL_URL`，取值为
平台对应列表的完整 URL。网货平台负责登录并控制是否允许嵌入，页面也提供新窗口入口。
生产环境修改上述地址后需要重新构建前端。

### 统计报关联调

统计报表 18 个入口统一使用 j10 统计服务，接口挂载在 `/statistics` 下（客户新增、客户下单、
客户毛利、客户应收、客户日报、客服成本、客服日报、客服日推进、销售成本、销售日报、
销售目标完成表、销售应收、运营日报、运单利润、车辆运单、资金流水、外调车油卡比例，
以及已有的销售目标页面）。默认前缀为 `/statistics`，如网关前缀不同，在环境文件中设置
`VITE_REPORT_API_BASE` 覆盖。开发环境默认展示本地演示数据；联调时设置
`VITE_USE_MOCK=false` 即走真实接口。导出接口与列表接口使用同一组筛选条件。

### 固定资产联调

固定资产的 15 个入口使用参考包的固定资产接口。Vite 将 `/fixed-asset-api` 代理到
`http://127.0.0.1:60002`，将部门、员工和字典使用的 `/fixed-asset-admin-api` 代理到
`http://127.0.0.1:60001`。可在 `.env.development.local` 用
`TMS_DEV_FIXED_ASSET_TARGET` 和 `TMS_DEV_FIXED_ASSET_ADMIN_TARGET` 覆盖目标。

生产网关需要配置相同的两个同源前缀并在转发时移除前缀。接口读取当前登录身份，参考服务
通过 `x-access-token` 校验企业和权限。若 TMS 和参考服务使用不同的认证体系，网关需完成身份映射。
资产状态、单据确认、盘点结果和折旧金额由固定资产服务维护。

### 🏗️ 发布时：编译并压缩代码

```sh
pnpm build
```

### 🧪 使用[Vitest](https://vitest.dev/)执行单元测试

```sh
pnpm test:unit
```

### ✅ 使用[`ESLint`](https://eslint.org/)检查代码

```sh
pnpm lint
```

## 🗂️ 目录结构说明

下面目录或文件为有效资源，其他目录或文件不要提交到服务端：

- `📁 .vscode`：存放vsc项目设置相关文件
- `🌍 public`：存放开放资源，比如比较大的图片文件、站点图标等各种静态资源
- `🧠 src`：存放资源和源码的目录，注意`.vue`文件文件名大写字母开头
  - `🌐 apis`：存放网络对接`api`接口实现
  - `🎨 assets`：小资源文件可以放图标文件或全局样式表
  - `🧩 components`：存放公用组件
  - `🔌 plugins`：存放自定义插件封装
  - `🛣️ router`：路由配置文件目录
  - `🗃️ stores`：状态管理文件目录
  - `🏷️ types`：存放公用类型定义文件目录
  - `🛠️ utils`：存放公用工具目录
  - `📄 views`：存放页面目录
  - `🚪 App.vue`：程序入口`vue`文件
  - `⚡ main.ts`：程序入口挂载以及插件装配文件
- `🧪 tests`：存放单元测试文件目录
- `🏠 index.html`：程序入口页面
- `📜 package.json`：第三方`JS`库管理配置文件
- `📦 pnpm-workspace.yaml`：pnpm工作空间配置
- `▶️ start.sh`：`Linux`下面的启动脚本
- `📝 README.md`：项目自述文件
- `🧭 .editorconfig`：编辑器配置文件
- `🔐 .env*`：为环境变量文件
- `🙈 .gitignore`：忽略配置文件
- `🟢 .nvmrc`：node版本配置
- `✨ .prettierignore`：美化忽略文件配置
- `💅 .prettierrc.json`: 代码美化配置文件
- `📘 env.d.ts`: 全局类型和环境变量类型配置文件
- `🧹 .eslint.config.ts`：为`eslint`配置文件
- `📐 tsconfig.*`：`TypeScript`配置文件
- `⚡ vite.config.ts`：`Vite`构建工具配置文件
- `🧪 vitest.config.ts`：单元测试配置文件
