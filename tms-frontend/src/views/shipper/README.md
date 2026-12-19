# 货主管理（shipper）

列表 + 批量操作 + 新建货主，路由：

| 路由 | 页面 | 说明 |
| --- | --- | --- |
| `/shipper/list` | `Index.vue` | 列表、表头筛选、五个批量操作 |
| `/shipper/add` | `CreatePage.vue` | 新建货主（独立表单页，带四张子表） |

接口按 **J8 货主服务** 对齐：`http://8.155.143.101:10500/shipper/doc.html`。

## 环境开关

全项目只有两个开关，写在 `.env.development.local`（被 `.gitignore` 忽略）：

```
VITE_USE_MOCK=false        # 登录 / 菜单 / 当前用户
VITE_USE_MOCK_API=false    # 业务接口（货主就在这里）
```

| VITE_USE_MOCK | VITE_USE_MOCK_API | 效果 |
| --- | --- | --- |
| 不写 / true | 不写 / true | 全 mock |
| true | false | mock 登录 + 真实业务接口 |
| false | false | 全真实 |

判定集中在 `src/config/env.ts` 的 `USE_REAL_API`，各模块不再读自己的 `VITE_*_REAL`。
改完必须重启 dev server（vite 不吃 .env 热更新）。

`.env.development` 里只剩代理前缀：

```
VITE_SHIPPER_URL=/shipper-api       # rewrite 后打到 8.155.143.101:10500/shipper
```

> 代理前缀**必须**是 `/shipper-api`，不能写成 `/shipper`：
> 前端路由本身是 `/shipper/list`、`/shipper/add`，代理会连页面导航一起转给后端，
> 页面会直接渲染出后端返回的 JSON（例如 `9995 [shipperId]参数值缺失`）。

两条路的差异只在 baseURL，`src/apis/shipper/index.ts` 里 `USE_REAL_API` 一处判断。

## 五个功能 → 真实接口

| 页面按钮 | 真实接口 | 入参 |
| --- | --- | --- |
| 分配业务负责人 | `PUT /assigntransaction` | `[{ shipperId, managerId }]`，按货主拆成数组 |
| 分配客服负责人 | `PUT /shipper/principal` | `{ shipperIdList, employeeIdList:[id], principalType:1 }` |
| 批量审核 | `PUT /audit` | `{ shipperIdList, auditStatus: 2通过/3驳回, auditRemark }` |
| 添加跟进记录 | `POST /follow/add` | `{ shipperId, trackWay, intervieweeName, trackTime, trackContent, nextTrackTime?, remark? }`，多选时前端循环逐条写 |
| 校验信息 | `PUT /pdresult` | `[{ shipperId }]` |

列表 `GET /Shipper/Manage/GetShipperList`、下拉 `GET /Shipper/Manage/GetShipperNames`、
详情 `GET /detail/{shipperId}`、跟进查询 `GET /track-query-page` 也一并接到了真实路径。

## 新建货主（`/shipper/add`）

后端接口是 **multipart/form-data**（见 OpenAPI「新建货主」），三个字段：

| 字段 | 内容 |
| --- | --- |
| `dto` | 货主信息 JSON 字符串（必填）：名称、简称、类型、负责人、税点、账期、是否开票等 |
| `consignorImageFile` | 营业执照图片（选填，单个） |
| `attachmentFiles` | 附件（选填，可多个） |

`src/apis/shipper/index.ts` 的 `createShipper(dto, files)` 自己拼 FormData
（没有用 `postWithFile`，因为它会把数组字段拍平成字符串）：

```ts
form.append('dto', JSON.stringify(dto))
if (files.consignorImage) form.append('consignorImageFile', files.consignorImage)
files.attachments?.forEach((file) => form.append('attachmentFiles', file))
```

页面上的四张子表都随 `dto` 提交：`contactList`（必填至少一条，姓名+电话）、
`invoiceList`、`paymentWayList`、`mailAddressList`（后三张整行没填的不提交）。

> 联系人在 `dto` 里发两份，键名分别是 `contactList` 和 `contacts`：
> 联调环境的 J8 服务把「至少一条联系人」的校验挂在 `contacts` 上
> （只发 `contactList` 会报 `[contacts]联系人信息至少一条`），而详情接口返回的是 `contactList`。

约定：

- 新货主提交后 `verifyFlag=0`（待校验）、`auditStatus=1`（待审核），和后端一致。
- 负责人 ID 直接传字符串（组织结构服务的雪花 ID），不转 number。
- 文件不走单独的文件服务，直接跟着表单上传。
- 编辑货主还没做；要做时复用 `CreatePage.vue`：接 `?shipperId=` → `getShipperDetail()` 回填 → `PUT /operate/{shipperId}`。

## 登录走真实服务（可选）

真实登录服务：`http://124.70.99.123:10201/login/doc.html`
（`/captcha`、`/auth-login`、`/get-menus`、`/current-user`、`/enterprise`、`/logout` 都有）

`vite.config.ts` 已加代理（写在 `/api` 之前，vite 按顺序匹配）：

```ts
'/api/login': { target: 'http://124.70.99.123:10201', rewrite: p => p.replace(/^\/api/, '') }
```

关掉 mock 即可生效（`.env.development.local`）：

```
VITE_USE_MOCK=false        # 关闭登录/菜单/用户信息的本地 mock
VITE_USE_MOCK_API=false    # 关闭业务 mock（货主等一起切真实，中间件也不再注册）
```

已验证：`/api/login/captcha` 经代理返回真实 `uuid + imageBase64`。

**两个已知差异（改登录页时注意）**：

1. `GET /enterprise` 现在**必传** `enterpriseName`（query），
   而 `src/apis/login/index.ts` 的 `getEnterprise()` 是不带参数调的，
   会得到 `9995 [enterpriseName]参数值缺失`。
2. `POST /auth-login` 必传 `enterpriseId`（由 `/enterprise?enterpriseName=` 取到），
   图形验证码 `captchaUuid` / `captchaCode` 一并带上。

订单模块没有真实后端（`/api` 代理到 Apifox 云 mock），关掉本地 mock 后订单接口仍走云 mock，
不影响货主/基础资料的联调。

## 编辑 / 删除 / 导出

| 页面入口 | 接口 | 说明 |
| --- | --- | --- |
| 行内「编辑」 | `PUT /operate/{shipperId}` | 复用 `CreatePage.vue`（路由 `/shipper/edit/:shipperId`），JSON 提交 |
| 工具栏「删除」 | `DELETE /delete?shipperIds=1&shipperIds=2` | 二次确认后批量逻辑删除；query 自己拼，避开 axios 的 `shipperIds[]=` 序列化 |
| 工具栏「导出」 | `GET /export` | 后端返回**下载地址**（JsonVOString），不是文件流；mock 返回 data URL 由页面触发下载 |

编辑模式的坑：四个子表（联系人/开票/银行/邮寄地址）回填时必须把
`contactId` / `invoiceId` / `paymentWayId` / `mailAddressId` 原样带回提交，
不带 id 后端会当成新增一条，子表就重复了。`toShipperDetailVO` 已经把四张子表都映射出来。

## 两个必须知道的接口差异

1. **校验信息（`/pdresult`）后端只回成功条数，不回缺项清单。**
   缺项规则在后端，前端没法列出"缺哪一项"。现在的做法：调完刷新列表，
   勾选的货主里 `verifyFlag !== 1` 的列入「未通过」表格，提示补全后重新校验。
   若后端愿意补 `problems[]`，在 `VerifyResultVO` 里加字段、页面换成明细表即可。

2. **`POST /follow/add` 的 `FollowAddDTO` 文档里没有 `shipperId`。**
   跟进记录一定挂在某个货主上，前端按 `shipperId` 传（`src/apis/shipper/type.ts` 已注明）。
   需要后端补这个字段，否则记录不知道属于谁。

## 还不能跑真实数据的原因

真实服务从 token 里解企业信息，不带 token 直接返回
`{"code":9994,"message":"服务器错误","data":"登录用户或企业信息缺失"}`（货主服务，已实测）；
组织结构服务不带 token 返回 `{"code":9999,"message":"登录信息已失效，请重新登录"}`。
两个代理都通，缺的只是登录态。

本地登录目前是 mock 账号（`admin/123456`，返回 `mock-token-admin`），过不去。
要跑真实数据，需要满足其一：

- 启动真实认证服务（`.env.development` 的 `VITE_AUTH_SERVER_URL`，默认 `http://localhost:10400`），用真实账号登录；
- 或提供一个有效 token，直接把这五个接口用脚本跑一遍验证。

**负责人下拉**：已接企业办公-组织结构服务的员工列表
`GET http://47.95.240.7:10202/enterprise-office/organization/employees/query`
（vite 代理 `/organization`，封装在 `src/apis/organization`）。
业务负责人和客服负责人共用一个员工列表，只取在职且启用的员工，一次拉 200 条。

注意 `employeeId` 是**字符串**（雪花 ID），从下拉 → 入参 → 回读全程按 string 传，
转 number 会丢精度、后端查不到人。`managerId` / `employeeIdList` 的类型已放宽为 `number | string`。

## mock 说明

mock 模式（`VITE_USE_MOCK_API` 未关闭）时由 `mock/mock-api.ts` 应答，路径与真实服务一致
（`/api/shipper/...` 前缀），内存 25 条货主，重启 dev server 重置。
新建货主也已 mock：`POST /api/shipper/Shipper/addShipper` 会解析 multipart 的 `dto`
（也接受直接发 JSON 便于调试），新记录插到列表最前面、`verifyFlag=0` / `auditStatus=1`，
名称重复返回「货主名称已存在」。
改后端契约时 mock 与 `src/apis/shipper` 要同步改，否则两边会漂。

## 还没做

- 详情抽屉的跟进记录时间线：`GET /track-query-page` 已封装成 `listShipperTracks`，抽屉里加个时间线即可。
- 货主名称查重：原型有 `queryByName`，J8 文档里没找到对应接口，暂不做（目前靠后端唯一索引兜，重复时接口会报错）。
- 编辑模式改营业执照/附件：`PUT /operate/{shipperId}` 是 JSON 接口，不收文件；要改图得先确认后端有没有单独的文件上传/回填接口。