# 车队管理

路径：`/fleet/list`（车务管理 → 车队管理）
入口组件：`FleetListPage.vue`，数据层：`fleet-data.ts`。

## 为什么单独做，而不是走通用列表页

车队除了自身字段，还挂三类关联数据：

| 关系 | 本地表 | 说明 |
| --- | --- | --- |
| 车队-司机 | `tms:fleet-driver:v1` | 从司机管理里选，`driverId` 关联 |
| 车队-车辆 | `tms:fleet-vehicle:v1` | 从车辆管理里选，绑定车牌 |
| 车队-银行卡 | `tms:fleet-bank:v1` | 可多张，`defaultFlag = 1` 为默认（唯一） |

通用页 `views/business/EntityListPage.vue` 只处理单表，所以车队单独实现；
但列表部分仍然复用 `ListPage` + `MyFormDialog`，风格与其他基础资料页一致。

## 页面结构

- **列表**：车队名称 / 速记码 / 车队长 / 联系方式 / 负责人 / 注册地址 / 绑定数量 / 审核状态 / 创建时间。
- **新增·编辑**：速记码、车队名称、车队长、车队长联系方式、身份证号、负责人、注册地址、备注。
- **查看/绑定抽屉**（点行内「查看/绑定」）：
  - 司机绑定：下拉只列未绑定本车队的司机，绑定后写入 `driverName / telephone / idCardNo` 快照；
  - 车辆绑定：下拉只列未绑定本车队的车辆，绑定后写入车牌 + 关联司机；
  - 银行卡：新增卡片，第一张自动设为默认；可「设为默认」；删除默认卡后自动把剩下的第一张补为默认。

## 接口对接提示

联调环境（`http://114.215.193.13:10089/affairs`）已提供：

- `POST /team/fleet/page` 分页、`POST /team/fleet/add` 新增、`GET /team/fleet/detail/{fleetId}` 详情
- `POST /team/bind/vehicle/*` 车队-车辆绑定相关
- 车队-司机绑定接口尚未在文档里看到，需要跟后端确认

替换步骤：把 `fleet-data.ts` 里的 `fleetTable / fleetDriverTable / fleetVehicleTable / fleetBankTable`
换成 `@/apis/fleet` 的异步调用，页面里对 `fleetXxxTable.all()` 的同步读取改为 `ref` + `await` 加载。

## 已知限制

- 车队表单暂未包含身份证正反面、银行卡附件的上传（`MyFormFile` 目前是占位），审核状态由后端返回，
  新增时固定 `auditStatus = 1`（待审核）。
- 绑定弹窗里的下拉数据来自本地司机/车辆表，接口接入后要换成 `POST /driver/page/query`、`POST /vehicle/page/query`。