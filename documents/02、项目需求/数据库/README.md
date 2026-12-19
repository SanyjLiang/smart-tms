# 执行`SQL`注意事项

***注意：这里存放初始的数据库结构，如果后续根据业务需要对数据库进行了修改，需要将新的数据库脚本备份到此目录下面。***

`SQL`文件说明:

- `zo_tms.sql`：包含建库、建表语句，<b style="color:red">必须执行</b>
- `zo_tms_init*.sql`：定义系统初始化必须要创建的数据，<b style="color:red">必须执行</b>
- `zo_tms_test*.sql`：定义开发测试数据，<b style="color:blue">可选执行</b>

在执行 `SQL` 文件的时候如果运行报错的话，检查你的 `sql_mode` 是否删除了下面的选项：

```txt
ONLY_FULL_GROUP_BY
NO_ZERO_DAT
NO_ZERO_IN_DATE
```

你可以通过下面命令行查看`sql_mode`情况

```sql
# 查看当前sql_mode
select @@sql_mode;
# 查看全局sql_mode
select @@global.sql_mode;
```

你可以通过下列指令修改（服务器重启后将会失效）

```sql
# 修改全局
set @@global.sql_mode = 'STRICT_TRANS_TABLES,ERROR_FOR_DIVISION_BY_ZERO,NO_ENGINE_SUBSTITUTION';
# 修改当前
set @@sql_mode = 'STRICT_TRANS_TABLES,ERROR_FOR_DIVISION_BY_ZERO,NO_ENGINE_SUBSTITUTION';
```

想要永久生效需要修改`my.ini`配置文件

在导入`sql`的时候还有可能因为数据库max_allowed_packet过小导致问题，通过下面命令修改

```	sql
set global max_allowed_packet=1024102416;
```

# 业务参考系统核心表

`zo_tms.sql` 共 181 张表。全库主键及关联 ID 字段统一为 `bigint unsigned`（雪花 ID 的取值可能超过有符号 `bigint` 上限 `9223372036854775807`，因此留出符号位；地区编码沿用 `t_area.area_code` 的 `int unsigned`），业务表以 `enterprise_id` 隔离，表间为逻辑外键，无真实 `FOREIGN KEY` 约束。非 ID 的数值列（`distance`、`count`、`last_number`、`update_version`）仍为有符号 `bigint`。

| 分区 | 核心表 | 说明 |
| --- | --- | --- |
| 公用服务 | `t_area`、`t_dict_key` / `t_dict_value`、`t_system_config`、`t_serial_number` / `t_serial_number_record`、`t_file`、`t_pic` | 地区、字典、系统参数、单号生成、文件资源 |
| 组织权限 | `t_oa_enterprise`、`t_department`、`t_employee`、`t_role` / `t_role_menu` / `t_role_employee` / `t_role_data_scope`、`t_menu` | 企业隔离与 `RBAC`，`enterprise_id` 为全局隔离键 |
| 基础资料 | `t_shipper*`、`t_driver*`、`t_vehicle*`、`t_fleet*`、`t_material_*`、`t_repair_plant`、`t_location` | 货主、司机、车辆、车队及业务资料主数据 |
| 订单与运单 | `t_order*`、`t_waybill*`、`t_transport_route*`、`t_cost_item` | 业务主干，订单→运单，运单下挂货物/费用/凭证/异常 |
| 费用结算 | `t_car_cost_*`、`t_pay_order*`、`t_receive_order*`、`t_oa_cost_apply` | 自有车费用、付款单、收款单及核销 |
| 油卡与 ETC | `t_oil_card*`、`t_etc*`、`t_waybill_oil_card_recharge_apply`、`t_driver_balance` / `t_driver_balance_record` | 油卡/ETC 余额变动、充值申请、司机钱包 |
| 审批流 | `t_flow`、`t_flow_task`、`t_flow_instance`、`t_flow_instance_task` / `t_flow_instance_task_record`、`t_flow_wait_handle` | 实例通过 `business_id` / `business_code` 挂接业务单据 |
| 资产与耗材 | `t_asset*`、`t_consumables*`、`t_category` | 采购/领用/调拨/盘点/折旧/报废 成套主子表 |
| 合同与电子签 | `t_contract*`、`t_esign_request_record` / `t_esign_notice_record` | 合同模板与签署方、e签宝请求与回调 |
| 消息与公告 | `t_msg`、`t_notice*`、`t_news*`、`t_help_doc*`、`t_sms_record`、`t_expired_certificate` | 站内消息、公告资讯、帮助文档、到期提醒 |

主链路：企业 → 员工/角色 → 基础资料 → 订单 → 运单 → 费用 → 付款单 / 收款单。

