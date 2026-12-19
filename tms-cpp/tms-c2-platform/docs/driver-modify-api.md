# 修改司机接口（c2-platform）

## 当前接口（C7）

使用 `PUT /driver`，请求头携带 `Authorization: Bearer <token>`，请求体为 JSON。入口为 [DriverController.h](../controller/driver/DriverController.h)。

- 必填字段为 `driverId`、`driverName`、`telephone`、`businessMode` 和 `shorthandCode`。其中 `driverId` 是正整数，`businessMode` 的取值为 1、2 或 3。
- 可选字段为 `vehicleClass`（字符串）。
- 修改成功后 `data` 返回司机 ID，司机重新进入待审核状态。

完整的请求和响应模型见本服务的 `/api-docs/oas-3.0.0.json`。

<details>
<summary>旧版 C2 接口（已停用，仅供迁移对照）</summary>

> 所属模块：`tms-c2-platform`
> 分支：`c2-driver-api-winksong`（基于最新 `c2` 的 6518d06a）
> 负责人：winksong
>
> 说明：组长已将司机模块迁移到 `tms-c2-platform`，组员的 `DriverController` 已实现列表 / 详情 / 新增 / 审核 / 删除。
> 本接口只补上缺口中的「修改司机」，独立成 `DriverModifyController`，不改动任何组员已有代码。

## 修改司机

- **方法 / 路径**：`PUT /driver/modify`
- **Swagger 标签**：司机档案修改接口
- **Controller**：`controller/driver/DriverModifyController.h`

### 请求体（JSON）

主键 `driverId` 必填，其余为可修改的司机档案字段（对应 `t_driver` 表）：

```json
{
  "driverId": "1000000000000001",
  "driverName": "张伟",
  "telephone": "13800138000",
  "businessMode": 1,
  "shorthandCode": "ZW",
  "emergencyContactName": "李娜",
  "emergencyContactPhone": "13900139000",
  "homeAddress": "北京市朝阳区建国路1号",
  "photo": "/driver/photo/zhangwei.jpg",
  "national": "汉族",
  "gender": 1,
  "birthday": "1990-01-01 00:00:00",
  "drivingLicense": "110101199001011234",
  "drivingLicenseNo": "110101199001011234",
  "vehicleClass": "A1",
  "issuingOrganizations": "北京市公安局交通管理局",
  "managerId": "20001",
  "remark": "演示数据",
  "status": 1
}
```

### 响应示例

```json
{
  "code": 200,
  "message": "success",
  "data": "1000000000000001"
}
```

`data` 为被修改司机的编号。详见 `domain/dto/driver/DriverModifyDTO.h`。

## 文件清单

```
tms-cpp/tms-c2-platform/
├── controller/driver/DriverModifyController.h/.cpp
├── domain/dto/driver/DriverModifyDTO.h
├── controller/Router.cpp                    (已注册 DriverModifyController)
└── zh-dict.yaml                             (已补充修改司机词条)
```

## 自测

1. 启动 `tms-c2-platform` 服务，打开 `http://localhost:8090/swagger/ui`。
2. 「司机档案修改接口」标签下应看到 `PUT /driver/modify`。
3. 当前返回示例数据（回显传入的 driverId）；接 DAO 后把 TODO 替换为真实更新即可。

</details>
