# 公用接口统一规范：C1–C8 选型与落地方案

> 数据来源：8 组 Swagger 公开的 `/api-docs/oas-3.0.0.json`（OAS 3.0.0），合计 219 个操作、218 条路径声明。
> 原始 OAS 与分析脚本：`api-review/f1-cost/groups/`（`analyze.mjs`、`diff.mjs`、`usage.mjs`、`scoring.mjs`，可复跑）。
> 8 个服务实测全部存活，鉴权失败统一返回 `{"code":401,"message":"empty token"}`。

## 一、结论

**推荐以 C8 的路径与命名约定作为全项目公用接口规范蓝本。** 综合得分 6.50，第 1；C2 以 6.20 紧随其后，是唯一可接受的备选。

**推荐 C8 的三条理由：**

1. **C2 与 C8 是仅有的两组「响应字段零 snake_case 泄漏」的方案。** 其余 6 组分别有 15–77 个下划线字段，前端必须写 `row.waybill_id`。这是最贵的长期成本。
2. **C8 是唯一能把 11 个下拉接口压成 1 个路径模板的组**：`data-selection/query-{对象}`。整个项目的选择项接口可以只用一条正则校验。
3. **C8 的动作词表只有 4 个**：`query-all` / `query-one` / `add-*` / `modify-*`，且变更一律 POST，没有 PUT/DELETE 的语义分歧。

**为什么不选 C2（次优）：** C2 文档更好（7 个示例、12 条错误码）、迁移成本更低（13/30），但它的选择项接口散在 5 个前缀、5 种模板下，且 `/driver/names`、`/shipper/names` 直接挂在根级——这正是「下拉接口记不住」的根源。C2 的优势项（文档、迁移）都是一次性可补的，而规范结构改不了。

**为什么不能直接用 C8 的文档：** C8 自身的文档质量是本组短板，选它的规范必须同时吸收别组的标准：

| 缺什么 | C8 现状 | 按谁的标准补 |
| --- | --- | --- |
| 响应示例 | 6/27 个接口有 | C7（24/27） |
| 错误码说明 | 0 条 4xx/5xx | C2（12 条） |
| PC 端前缀 | 只有 `/app/` | 本方案补充 `/admin/common/` 对称约定 |

## 二、8 组评分

权重：命名规范 30%、文档完整 25%、能力覆盖 20%、迁移成本 15%、契约一致 10%。

| 排名 | 组 | 总分 | 命名规范 | 文档完整 | 能力覆盖 | 迁移成本 | 契约一致 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | **C8** | **6.50** | 10.00 | 3.00 | 10.00 | 0.00 | 7.50 |
| 2 | C2 | **6.20** | 5.60 | 4.80 | 9.63 | 4.30 | 7.50 |
| 3 | C1 | **5.20** | 4.25 | 2.32 | 10.00 | 4.00 | 7.50 |
| 4 | C7 | **4.92** | 0.00 | 8.28 | 10.00 | 0.70 | 7.50 |
| 5 | C5 | **3.91** | 0.00 | 3.27 | 10.00 | 2.30 | 7.50 |
| 6 | C3 | **3.59** | 0.60 | 2.24 | 10.00 | 2.70 | 4.50 |
| 7 | C4 | **3.42** | 0.00 | 2.38 | 9.63 | 1.00 | 7.50 |
| 8 | C6 | **3.30** | 0.70 | 1.79 | 10.00 | 1.30 | 4.50 |

「迁移成本」= 现有两个前端已调用的 30 条公用接口路径中，该组能直接命中的比例（越高越省事）。

### 权重敏感性

结论对权重是否敏感，直接决定这个推荐该不该信。换三套权重重算：

| 权重方案 | 第 1 | 第 2 | 第 3 |
| --- | --- | --- | --- |
| 本报告（重规范） | **C8** 6.50 | C2 6.20 | C1 5.20 |
| 重落地（迁移 25%） | **C2** 5.97 | C8 5.62 | C1 5.02 |
| 重文档 | **C8** 6.30 | C2 6.18 | C7 5.72 |

只有把「迁移成本」提到 25% 时 C2 才会反超。也就是说：**如果团队认为「一次改 30 处调用」的成本高于长期规范收益，就选 C2；否则选 C8。** 这两组是仅有的可选项，其余 6 组在任何权重下都进不了前二。

## 三、同一功能的 8 种写法

8 组的**功能完全对等**，但命名毫无交集——180 条路径里没有一条是 8 组共有的。

| 能力 | C1 | C2 | C3 | C4 | C5 | C6 | C7 | C8 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 地区 | `/data-selection/area/query-children` | `/area/values` | `/data-selection/area/children` | `/region/query-child-names` | `/data-selection/area/children` | `/area/query-children` | `/area/query-children` | `/app/common/data-selection/query-area` |
| 数据字典 | `/data-selection/dictionary/query-all` | `/dict/values` | `/data-selection/dict/options` | `/dict/query-name-list` | `/data-selection/dictionary/query-all` | `/dict/query-values` | `/dict/query-options` | `/app/common/data-selection/query-dict-name` |
| 司机 | `/data-selection/driver-name-list` | `/driver/names` | `/data-selection/driver/query-all` | `/driver/query-name-page` | `/common/driver/names` | `/common/driver/names` | `/driver/query-name-list` | `/app/common/data-selection/query-driver` |
| 车辆 | `/data-selection/vehicle-name-list` | `/data-selection/vehicle/query-all` | `/data-selection/vehicle/query-all` | `/vehicle/query-all` | `/common/vehicle/names` | `/data-select/vehicle-names` | `/selection/query-vehicles` | `/app/common/data-selection/query-vehicle` |
| 挂车 | `/data-selection/trailer-name-list` | `/data-selection/bracket/query-all` | `/data-selection/bracket/query-all` | `/bracket/query-all` | `/common/trailer/names` | `/trailer/query-name-list` | `/selection/query-brackets` | `/app/common/data-selection/query-trailer` |
| 车队 | `/fleet/query-names` | `/data-selection/fleet/query-all` | `/data-selection/fleet/query-all` | `/fleet/query-all` | `/common/fleet/names` | `/common/fleet/names` | `/selection/query-fleets` | `/app/common/data-selection/query-fleet` |
| 货主 | `/data-selection/shipper/query-all` | `/shipper/names` | `/data-selection/shipper/query-all` | `/owner/query-name-page` | `/common/shipper/names` | `/data-select/shipper-names` | `/shipper/query-name-list` | `/app/common/data-selection/query-shipper` |
| 员工 | `/employee/list` | `/data-selection/employee/list` | `/data-selection/employee/options` | `/employee/list` | `/common/employee/query-all` | `/data-select/employee-names` | `/employee/query-names` | `/app/common/data-selection/query-employee` |
| 油卡 | `/oil/query-card-names` | `/data-selection/oil-card/list` | `/data-selection/oil-card/query-all` | `/driver-oil-card/list` | `/dataselect/oil-card/query` | `/api/driver/oil-card/list` | `/oil-card/query-names` | `/app/common/data-selection/query-oil-card` |
| 司机银行卡 | `/driver/bank/list` | `/data-selection/driver-bank/list` | `/data-selection/bank-card/options` | `/driver-bank-card/list` | `/dataselect/driver-bank/query` | `/api/driver/bank-card/list` | `/driver-bank/query-names` | `/app/common/data-selection/query-driver-bank` |
| 费用科目 | `/cost/query-categories` | `/data-selection/cost-category/list` | `/data-selection/cost-item/query-all` | `/car-cost-category/list` | `/dataselect/cost-category/query` | `/data-select/query-in-transit-cost-item-list` | `/selection/query-car-cost-categories` | `/app/common/data-selection/query-car-cost-category` |
| 文件上传 | `/file/upload` | `/file/upload-file` | `/file/upload-file` | `/file/upload` | `/support/file/upload` | `/file/upload` | `/file/upload` | `/app/common/file/upload` |
| 文件下载 | `/file/download` | `/file/download` | `/file/download` | `/file/download` | `/common/file/download` | `/file/download` | `/file/download/{fileId}` | `/app/common/file/download` |
| 文件取URL | `/file/url` | `/file/get-url` | `/file/geturl` | `/file/query-by-file-key` | `/common/file/url` | `/file/query-url` | `/file/query-url` | `/app/common/file/query-by-key` |
| 通知列表 | `/notice/page` | `/notice/list` | `/notice` | `/notice/page` | `/notice/employee/query` | `/notice/query-all` | `/notice/query-all` | `/app/common/notice/query-all` |
| 通知详情 | `/notice/detail` | `/notice/detail` | `/notice/query-one` | `/notice/{noticeId}` | `/notice/employee/view/{noticeId}` | `/notice/query-one` | `/notice/query-one` | `/app/common/notice/query-one` |
| 轮播图 | `/home/banner-list` | `/home/query-carousel` | `/caroucel` | `/home/query-pic-list` | `/pic/list` | `/home/banners` | `/home/query-carousel-list` | `/app/common/home/query-all` |
| 用户协议 | `/my/agreement` | `/my/query-user-agreement` | `/my/user-agreement` | `/my/query-user-agreement` | `/mine/query-user-agreement` | `/agreement/query-one` | `/profile/query-user-agreement` | `/app/common/mine/query-user-agreement` |
| 隐私条款 | `/my/privacy` | `/my/query-privacy-agreement` | `/my/privacy-policy` | `/my/query-privacy` | `/mine/query-privacy-agreement` | `/agreement/query-one` | `/profile/query-privacy-policy` | `/app/common/mine/query-privacy-policy` |
| 客服 | `/my/contact` | `/my/query-customer-service` | `/my/customer-service` | `/my/query-customer-service` | `/customer-service/send` | `/customer-service/info` | `/profile/query-customer-service` | `/app/common/mine/add-customer-service` |
| 意见反馈 | `/my/feedback` | `/my/add-feedback` | `/my/add-feedback` | `/my/add-feedback` | `/mine/add-feedback` | `/feedback/submit` | `/profile/add-feedback` | `/app/common/mine/add-feedback` |
| 运单详情 | `/waybill/query-one` | `/waybill/query-detail` | `/waybill/getDetail/{waybillId}` | `/waybill/query-waybill-detail` | `/waybill/getDetail/{waybillId}` | `/waybill/query-detail` | `/waybill/query-detail` | `/app/common/waybill/query-one` |
| 装卸货记录 | `/waybill/goodsrecord/query-all` | `/waybill/query-voucher-list` | `/waybill/voucher/getVoucherListByWaybillId/{waybillId}` | **缺** | `/waybill/voucher/list` | `/waybill/query-loading-unloading-list` | `/waybill/query-load-unload-record-list` | `/app/common/waybill/query-load-unload-all` |
| 装卸货详情 | `/waybill/goodsrecord/query-one` | `/waybill/query-voucher` | `/waybill/voucher/getDetail/{waybillVoucherId}` | `/common/queryLoading` | `/waybill/voucher/detail` | `/waybill/voucher/detail` | `/waybill/query-load-unload` | `/app/common/waybill/query-load-unload-one` |
| 新增装卸货 | `/waybill/add-load-unload` | `/waybill/voucher` | `/waybill/voucher/add` | `/common/add-loading` | `/waybill/voucher/add` | `/waybill/add-loading-record` | `/waybill/add-loading-voucher` | `/app/common/waybill/add-load-unload` |
| 修改装卸货 | `/waybill/modify-load-unload` | **缺** | `/waybill/voucher/modify` | `/waybill/modify-load` | `/waybill/modify-load-unload` | `/waybill/modify-load-unload` | `/waybill/modify-loading-voucher` | `/app/common/waybill/modify-load-unload` |
| 修改铅封号 | `/waybill/modify-lead-seal` | `/waybill/lead-seal` | `/waybill/modify-lead-seal` | `/waybill/modify-lead-seal` | `/waybill/modify-lead-seal` | `/waybill/modify-seal-number` | `/waybill/modify-lead-seal-number` | `/app/common/waybill/modify-lead-seal` |

## 四、下拉/选择项接口的收敛度

11 个下拉接口占公用接口的 41%，也是联调最高频的部分。**路径模板数** = 前端需要记住几种写法。

| 组 | 覆盖 | 容器前缀数 | 路径模板数 | 模板清单 |
| --- | --- | --- | --- | --- |
| C1 | 11/11 | 6 | **8** | `/data-selection/{对象}-name-list`<br>`/data-selection/{对象}/query-all`<br>`/data-selection/area/query-children`<br>`/driver/bank/list`<br>`/employee/list`<br>`/fleet/query-names`<br>`/oil/query-card-names`<br>`/cost/query-categories` |
| C2 | 11/11 | 5 | **5** | `/data-selection/{对象}/query-all`<br>`/data-selection/{对象}/list`<br>`/dict/values`<br>`/{对象}/names`<br>`/area/values` |
| C3 | 11/11 | 1 | **3** | `/data-selection/{对象}/query-all`<br>`/data-selection/{对象}/options`<br>`/data-selection/{对象}/children` |
| C4 | 11/11 | 10 | **4** | `/{对象}/query-all`<br>`/{对象}/list`<br>`/{对象}/query-name-page`<br>`/region/query-child-names` |
| C5 | 11/11 | 3 | **5** | `/common/{对象}/names`<br>`/dataselect/{对象}/query`<br>`/common/{对象}/query-all`<br>`/data-selection/area/children`<br>`/data-selection/dictionary/query-all` |
| C6 | 11/11 | 6 | **7** | `/data-select/{对象}-names`<br>`/data-select/query-in-transit-cost-item-list`<br>`/common/{对象}/names`<br>`/api/driver/{对象}/list`<br>`/trailer/query-name-list`<br>`/area/query-children`<br>`/dict/query-values` |
| C7 | 11/11 | 8 | **5** | `/selection/query-{对象}`<br>`/{对象}/query-name-list`<br>`/{对象}/query-names`<br>`/dict/query-options`<br>`/area/query-children` |
| C8 | 11/11 | 1 | **1** | `/app/common/data-selection/query-{对象}` |

## 五、命名纪律实测

| 组 | snake_case 请求参数 | 小写连写参数 | snake_case 响应字段 | camelCase 路径段 | 重复 query 参数 | 无描述字段 |
| --- | --- | --- | --- | --- | --- | --- |
| C1 | 0 | 0 | **1** | 0 | **3** | **3** |
| C2 | 0 | 0 | 0 | 0 | **5** | 0 |
| C3 | **1** | **3** | **60** | **3** | **2** | **1** |
| C4 | **5** | 0 | **77** | **2** | **4** | **24** |
| C5 | **3** | 0 | **23** | **1** | **4** | 0 |
| C6 | 0 | **1** | **19** | 0 | **5** | **6** |
| C7 | **7** | 0 | **15** | 0 | 0 | 0 |
| C8 | 0 | 0 | 0 | 0 | **3** | **1** |

## 六、现有代码的兼容度（迁移成本）

现有两个前端一共调用 **30 条**公用接口路径，各组能直接命中的数量：

| 组 | 直接命中 | 占比 |
| --- | --- | --- |
| C2 | 13/30 | 43% |
| C1 | 12/30 | 40% |
| C3 | 8/30 | 27% |
| C5 | 7/30 | 23% |
| C6 | 4/30 | 13% |
| C4 | 3/30 | 10% |
| C7 | 2/30 | 7% |
| C8 | 0/30 | 0% |

> 现状：PC 端与移动端同时混用 C1+C2+C3+C5 四套路径，没有任何一组能覆盖过半。
> 这就是「同一份代码在不同组的服务上随机 404」的根因，也是必须统一的原因。

## 七、各组关键缺陷

| 组 | 硬伤 |
| --- | --- |
| C1 | 选择项散在 6 个容器前缀、8 种模板；`/data-selection` 下并存 `-name-list` 与 `/query-all` 两种形状；3 处重复 query 参数；`actual_name` 字段泄漏 |
| C2 | `/driver/names`、`/shipper/names` 挂在根级，与 `/data-selection/*` 分裂；`/waybill/voucher` 同一路径 POST+PUT 两用；5 处重复参数 |
| C3 | `/caroucel` 拼写错误；`getDetail`、`getVoucherListByWaybillId` 是 camelCase 路径；`fileid`/`filekey`/`filename` 小写连写；**60 个 snake_case 响应字段**；**0 个响应示例** |
| C4 | `/common/queryLoading`、`/common/queryLoadinglist` 大小写不一致的 camelCase 路径；**缺「装卸货记录列表」能力**；**77 个 snake_case 响应字段**、24 个字段无描述（均最差） |
| C5 | 同一份文档里 `/dataselect/*` 与 `/data-selection/*` 两种拼写并存；`/common/file/*` 与 `/support/file/upload` 分裂（移动端已在调文档里不存在的 `/common/file/upload`） |
| C6 | `/api/driver/*` 前缀只占 2/30 条；`GetNoticeListPageDTO`、`GetShipperNamePageDTO` 用 Java getter 命名；5 处重复参数；1 个接口无 summary |
| C7 | 7 个 snake_case 请求参数（最差）；`load-unload` 与 `loading-voucher` 术语漂移；`/file/download/{fileId}` 用路径变量而其余全部用 query |
| C8 | 变更全用 POST（无 PUT，语义降级但一致）；文档仅 6/27 示例、0 条错误码；只有 `/app/` 前缀，缺 PC 端对称约定 |

## 八、统一规范（可直接执行）

```
1. 前缀。移动端 /app/common/{模块}/...，PC 管理端 /admin/common/{模块}/...。
   模块取值固定：data-selection  file  notice  home  mine  waybill

2. 方法。查询一律 GET + query 参数；变更一律 POST + JSON body。不使用 PUT / DELETE。

3. 动作词表只有 4 个：
   query-all  列表（分页）      query-one  详情
   add-*      新增              modify-*   修改

4. 下拉/选择项统一收口到 data-selection/query-{对象}，一个能力一条路径，不再分资源子路径：
   query-area                  query-dict-name         query-driver
   query-vehicle               query-trailer          query-fleet
   query-shipper               query-employee         query-oil-card
   query-driver-bank           query-car-cost-category

5. 文件三件套固定：
   POST file/upload            GET  file/download      GET  file/query-by-key

6. 字段命名一律 camelCase。禁止出现下划线的请求参数与响应字段。
   禁止 fileid / filekey / filename 这类小写连写。

7. 响应体固定 {"code":int,"message":string,"data":any}，成功 code=10000。
   分页 data 固定 {pageIndex,pageSize,total,pages,rows}。

8. 每个接口必须同时具备：summary、请求示例、响应示例、400/401/500 三条错误码说明。
```

## 九、迁移对照（现有调用 → 目标路径）

PC 端按本方案换成 `/admin` 前缀（C8 只提供了 `/app`）。

| 端 | 现有路径 | 目标路径 |
| --- | --- | --- |
| Mobile | `/common/file/url` | `/app/common/file/query-by-key` |
| Mobile | `/cost/query-categories` | `/app/common/data-selection/query-car-cost-category` |
| Mobile | `/data-selection/bracket/query-all` | `/app/common/data-selection/query-trailer` |
| Mobile | `/data-selection/shipper/query-all` | `/app/common/data-selection/query-shipper` |
| Mobile | `/data-selection/vehicle-name-list` | `/app/common/data-selection/query-vehicle` |
| Mobile | `/dict/values` | `/app/common/data-selection/query-dict-name` |
| Mobile | `/file/upload-file` | `/app/common/file/upload` |
| Mobile | `/notice/detail` | `/app/common/notice/query-one` |
| Mobile | `/notice/page` | `/app/common/notice/query-all` |
| Mobile | `/oil/query-card-names` | `/app/common/data-selection/query-oil-card` |
| Mobile | `/waybill/modify-lead-seal` | `/app/common/waybill/modify-lead-seal` |
| Mobile | `/waybill/modify-load-unload` | `/app/common/waybill/modify-load-unload` |
| Mobile | `/waybill/voucher/add` | `/app/common/waybill/add-load-unload` |
| Mobile | `/waybill/voucher/detail` | `/app/common/waybill/query-load-unload-one` |
| Mobile | `/waybill/voucher/list` | `/app/common/waybill/query-load-unload-all` |
| PC | `/cost/query-categories` | `/admin/common/data-selection/query-car-cost-category` |
| PC | `/data-selection/bracket/query-all` | `/admin/common/data-selection/query-trailer` |
| PC | `/data-selection/cost-category/list` | `/admin/common/data-selection/query-car-cost-category` |
| PC | `/data-selection/driver-bank/list` | `/admin/common/data-selection/query-driver-bank` |
| PC | `/data-selection/employee/list` | `/admin/common/data-selection/query-employee` |
| PC | `/data-selection/fleet/query-all` | `/admin/common/data-selection/query-fleet` |
| PC | `/data-selection/oil-card/list` | `/admin/common/data-selection/query-oil-card` |
| PC | `/data-selection/vehicle/query-all` | `/admin/common/data-selection/query-vehicle` |
| PC | `/driver/names` | `/admin/common/data-selection/query-driver` |
| PC | `/file/query-url` | `/admin/common/file/query-by-key` |
| PC | `/file/upload` | `/admin/common/file/upload` |
| PC | `/fleet/query-names` | `/admin/common/data-selection/query-fleet` |
| PC | `/oil/query-card-names` | `/admin/common/data-selection/query-oil-card` |
| PC | `/shipper/names` | `/admin/common/data-selection/query-shipper` |
| PC | `/support/file/upload` | `/admin/common/file/upload` |

## 十、落地顺序建议

1. **先定规范**：以第八节为准发布，8 组按此对齐；C8 补齐示例与错误码文档。
2. **网关兜底**：在 `39.106.163.202:10001` 上加路径重写，把 8 组现有路径别名到统一路径，让前端可以在后端改完之前先联调。
3. **前端切换**：按第九节把 30 处调用一次改完（PC 在 `src/apis/selection`、`src/apis/finance`；移动端在 `src/api/business`）。
4. **后端收敛**：7 组下线各自的公用服务实现，只保留一份；`tms-c1-common` … `tms-c8-common` 最终只留一个。
5. **加校验**：把第八节写成 lint/CI 检查（路径正则 + 字段正则），防止再次分叉。

## 十一、需要各组确认的问题

| # | 问题 | 影响 |
| --- | --- | --- |
| 1 | C8 组是否愿意承担规范主体的维护（补齐示例与错误码文档）？ | 决定规范由谁长期负责 |
| 2 | 网关 `39.106.163.202:10001` 是否支持 `/app` `/admin` 这类端前缀路由？ | 决定前缀方案能否直接落地 |
| 3 | 是否接受「变更一律 POST、不用 PUT/DELETE」？ | C8 如此，其余 7 组现有 PUT 要改 |
| 4 | 文件上传到底走哪条路径？C5 文档写 `/support/file/upload`，而移动端 `upload.ts` 在调 `/common/file/upload` | 移动端附件上传可能一直 404 |
| 5 | 401 响应只返回 `{code,message}`、没有 `data`，是否统一补 `data:null`？ | 前端拦截器需按两种形状容错 |
| 6 | 各组 `data-selection` 的入参是否统一为 `keyword/pageIndex/pageSize/status`？ | 影响前端能否复用同一个下拉组件 |

## 附：评分口径

命名规范（10 分起扣，扣满为止）：

```
− min(snake_case 请求参数 × 0.8, 3.5)
− min(小写连写参数 × 0.8, 1.6)
− min(snake_case 响应字段 × 0.25, 3.0)
− min(camelCase 路径段 × 1.5, 3.0)
− min((选择项容器前缀数 − 1) × 0.6, 3.0)
− min((选择项路径模板数 − 1) × 0.5, 2.5)
```

文档完整（0–10）：响应示例比例 × 5 + min(错误码条数 / 12 × 2, 2) + (1.5 − 重复参数扣分) + (1.5 − 无描述字段扣分)。

能力覆盖：27 项能力（11 个选择项、文件 3 项、通知 2 项、轮播、协议类 4 项、运单类 6 项）的覆盖率。

契约一致：VO/DTO 后缀是否混用、是否有 `GetXxxDTO` / 小写开头类名。

