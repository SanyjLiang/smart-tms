-- ============================================================
-- 单据操作记录（t_data_tracer）数据字典增量脚本
-- 适用场景：数据库已按 zo_tms.sql / zo_tms_init_dict.sql 初始化过，需要补本次新增的字典项
-- 执行方式：mysql -h<host> -u<user> -p<password> zo_tms < zo_tms_init_dict_data_tracer.sql
-- 幂等性：脚本开头会先删除本脚本负责的三个字典键（及其字典值），可重复执行
-- 说明：业务代码只使用 value_code，中文名称统一在字典中维护，新增类型只需追加字典项，无需改代码
-- ============================================================
USE `zo_tms`;
SET NAMES utf8mb4;

-- 清理旧数据（按 key_code 删除，避免主键冲突）
DELETE FROM `t_dict_value`
WHERE `dict_key_id` IN (
    SELECT `dict_key_id` FROM (
        SELECT `dict_key_id` FROM `t_dict_key`
        WHERE `key_code` IN ('dataTracerBillType', 'dataTracerOperateType', 'dataTracerOperatorType')
    ) AS tmp_key
);

DELETE FROM `t_dict_key`
WHERE `key_code` IN ('dataTracerBillType', 'dataTracerOperateType', 'dataTracerOperatorType');

-- 字典键
INSERT INTO `t_dict_key`
    (`dict_key_id`, `key_code`, `key_name`, `remark`, `deleted_flag`, `update_time`, `create_time`)
VALUES
    (118, 'dataTracerBillType', '单据操作记录-单据类型', NULL, 0, NOW(), NOW()),
    (119, 'dataTracerOperateType', '单据操作记录-操作类型', NULL, 0, NOW(), NOW()),
    (120, 'dataTracerOperatorType', '单据操作记录-操作人类型', NULL, 0, NOW(), NOW());

-- 字典值：单据类型（t_data_tracer.business_type）
INSERT INTO `t_dict_value`
    (`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
VALUES
    (277, 118, '1', '车辆', NULL, 1, 0, NOW(), NOW()),
    (278, 118, '2', '挂车', NULL, 2, 0, NOW(), NOW()),
    (279, 118, '3', '司机', NULL, 3, 0, NOW(), NOW()),
    (280, 118, '4', '车队', NULL, 4, 0, NOW(), NOW());

-- 字典值：操作类型（t_data_tracer.operate_type）
INSERT INTO `t_dict_value`
    (`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
VALUES
    (281, 119, '1', '新增', NULL, 1, 0, NOW(), NOW()),
    (282, 119, '2', '修改', NULL, 2, 0, NOW(), NOW()),
    (283, 119, '3', '删除', NULL, 3, 0, NOW(), NOW()),
    (284, 119, '4', '审核', NULL, 4, 0, NOW(), NOW()),
    (285, 119, '5', '分配负责人', NULL, 5, 0, NOW(), NOW()),
    (286, 119, '6', '启用/停用', NULL, 6, 0, NOW(), NOW()),
    (287, 119, '7', '绑定', NULL, 7, 0, NOW(), NOW()),
    (288, 119, '8', '解绑', NULL, 8, 0, NOW(), NOW());

-- 字典值：操作人类型（t_data_tracer.operator_type）
INSERT INTO `t_dict_value`
    (`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
VALUES
    (289, 120, '1', '员工', NULL, 1, 0, NOW(), NOW()),
    (290, 120, '2', '司机', NULL, 2, 0, NOW(), NOW()),
    (291, 120, '3', '货主', NULL, 3, 0, NOW(), NOW()),
    (292, 120, '4', '系统', NULL, 4, 0, NOW(), NOW());

-- 校验：应返回 3 个字典键、15 个字典值
-- SELECT k.key_code, v.value_code, v.value_name FROM t_dict_key k
--   INNER JOIN t_dict_value v ON v.dict_key_id = k.dict_key_id
--  WHERE k.key_code LIKE 'dataTracer%' ORDER BY k.key_code, v.sort;
