-- Change DataBase
USE `zo_tms`;
SET NAMES utf8mb4;

-- ---------------------------------------------------------------------------
-- Data dictionary of the bill log (single document log).
--
-- The bill type and the operate type of the bill log are maintained by the
-- data dictionary, so the business modules never hardcode them.
--
--   dictionary key : c1_test_syslog_business_type  -> bill type
--   dictionary key : c1_test_syslog_operate_type   -> operate type
--
-- The bill log service is provided by the j2 group, its endpoint is
-- POST /data/tracer/log/add and it accepts the numeric code of the entries
-- below together with the Chinese name of the entry.
--
-- The C++ modules look the entry up by the Chinese name, so the value_name of
-- an entry must match the Chinese text of the dictionary in the module
-- (zh-dict.yaml). For example the order module uses "订单" for the bill type
-- and "保存" / "更新" for the operate types.
--
-- This script is idempotent, it can be executed more than once.
-- The dictionary key ids and the dictionary value ids are taken from the
-- unused range of zo_tms_init_dict.sql.
-- ---------------------------------------------------------------------------

-- Dictionary key of the bill type
INSERT INTO `t_dict_key`
(`dict_key_id`, `key_code`, `key_name`, `remark`, `deleted_flag`, `update_time`, `create_time`)
SELECT 118, 'c1_test_syslog_business_type', '单据类型', '单据日志的单据类型', 0, NOW(), NOW()
WHERE NOT EXISTS (
    SELECT 1 FROM (SELECT `key_code` FROM `t_dict_key`) AS k
    WHERE k.`key_code` = 'c1_test_syslog_business_type'
);

-- Dictionary key of the operate type
INSERT INTO `t_dict_key`
(`dict_key_id`, `key_code`, `key_name`, `remark`, `deleted_flag`, `update_time`, `create_time`)
SELECT 119, 'c1_test_syslog_operate_type', '操作类型', '单据日志的操作类型', 0, NOW(), NOW()
WHERE NOT EXISTS (
    SELECT 1 FROM (SELECT `key_code` FROM `t_dict_key`) AS k
    WHERE k.`key_code` = 'c1_test_syslog_operate_type'
);

-- Bill types, the codes follow the prototype of the system log pages.
-- The codes of the bill types which are not listed here are maintained by
-- the group that owns the related module.
INSERT INTO `t_dict_value`
(`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
SELECT 277, (SELECT `dict_key_id` FROM `t_dict_key` WHERE `key_code` = 'c1_test_syslog_business_type' LIMIT 1), '6', '运单', NULL, 1, 0, NOW(), NOW()
WHERE NOT EXISTS (
    SELECT 1 FROM (SELECT `dict_value_id` FROM `t_dict_value`) AS v
    WHERE v.`dict_value_id` = 277
);

INSERT INTO `t_dict_value`
(`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
SELECT 278, (SELECT `dict_key_id` FROM `t_dict_key` WHERE `key_code` = 'c1_test_syslog_business_type' LIMIT 1), '7', '订单', NULL, 2, 0, NOW(), NOW()
WHERE NOT EXISTS (
    SELECT 1 FROM (SELECT `dict_value_id` FROM `t_dict_value`) AS v
    WHERE v.`dict_value_id` = 278
);

INSERT INTO `t_dict_value`
(`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
SELECT 279, (SELECT `dict_key_id` FROM `t_dict_key` WHERE `key_code` = 'c1_test_syslog_business_type' LIMIT 1), '8', '付款单', NULL, 3, 0, NOW(), NOW()
WHERE NOT EXISTS (
    SELECT 1 FROM (SELECT `dict_value_id` FROM `t_dict_value`) AS v
    WHERE v.`dict_value_id` = 279
);

INSERT INTO `t_dict_value`
(`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
SELECT 280, (SELECT `dict_key_id` FROM `t_dict_key` WHERE `key_code` = 'c1_test_syslog_business_type' LIMIT 1), '9', '收款单', NULL, 4, 0, NOW(), NOW()
WHERE NOT EXISTS (
    SELECT 1 FROM (SELECT `dict_value_id` FROM `t_dict_value`) AS v
    WHERE v.`dict_value_id` = 280
);

INSERT INTO `t_dict_value`
(`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
SELECT 281, (SELECT `dict_key_id` FROM `t_dict_key` WHERE `key_code` = 'c1_test_syslog_business_type' LIMIT 1), '10', '油卡', NULL, 5, 0, NOW(), NOW()
WHERE NOT EXISTS (
    SELECT 1 FROM (SELECT `dict_value_id` FROM `t_dict_value`) AS v
    WHERE v.`dict_value_id` = 281
);

-- Operate types
INSERT INTO `t_dict_value`
(`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
SELECT 282, (SELECT `dict_key_id` FROM `t_dict_key` WHERE `key_code` = 'c1_test_syslog_operate_type' LIMIT 1), '1', '保存', NULL, 1, 0, NOW(), NOW()
WHERE NOT EXISTS (
    SELECT 1 FROM (SELECT `dict_value_id` FROM `t_dict_value`) AS v
    WHERE v.`dict_value_id` = 282
);

INSERT INTO `t_dict_value`
(`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
SELECT 283, (SELECT `dict_key_id` FROM `t_dict_key` WHERE `key_code` = 'c1_test_syslog_operate_type' LIMIT 1), '2', '更新', NULL, 2, 0, NOW(), NOW()
WHERE NOT EXISTS (
    SELECT 1 FROM (SELECT `dict_value_id` FROM `t_dict_value`) AS v
    WHERE v.`dict_value_id` = 283
);

INSERT INTO `t_dict_value`
(`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
SELECT 284, (SELECT `dict_key_id` FROM `t_dict_key` WHERE `key_code` = 'c1_test_syslog_operate_type' LIMIT 1), '3', '删除', NULL, 3, 0, NOW(), NOW()
WHERE NOT EXISTS (
    SELECT 1 FROM (SELECT `dict_value_id` FROM `t_dict_value`) AS v
    WHERE v.`dict_value_id` = 284
);

INSERT INTO `t_dict_value`
(`dict_value_id`, `dict_key_id`, `value_code`, `value_name`, `remark`, `sort`, `deleted_flag`, `update_time`, `create_time`)
SELECT 285, (SELECT `dict_key_id` FROM `t_dict_key` WHERE `key_code` = 'c1_test_syslog_operate_type' LIMIT 1), '4', '审核', NULL, 4, 0, NOW(), NOW()
WHERE NOT EXISTS (
    SELECT 1 FROM (SELECT `dict_value_id` FROM `t_dict_value`) AS v
    WHERE v.`dict_value_id` = 285
);
