-- Change DataBase
USE `zo_tms`;
SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- 系统参数-「我的」模块协议类配置
-- 说明：
--   1. config_key 与 zo_tms/tms-c1-common 的 AgreementService 入参一致
--      （query-user-agreement 查 user_agreement，query-privacy-policy 查 privacy_agreement），
--      键名变更需同步修改 AgreementService 调用方，否则接口会抛
--      "agreement config was not found for type: xxx"。
--   2. config_value 为占位示例正文，正式上线前由运营在系统配置中维护真实协议内容。
INSERT INTO `t_system_config` (`system_config_id`, `config_name`, `config_key`, `config_value`, `remark`, `create_time`, `update_time`) VALUES
(9000000000000000001,'用户协议','user_agreement','本协议为示例内容，正式内容由运营在系统配置中维护。','用户协议（我的-协议）',NOW(),NOW()),
(9000000000000000002,'隐私条款','privacy_agreement','本隐私条款为示例内容，正式内容由运营在系统配置中维护。','隐私条款（我的-隐私）',NOW(),NOW());

SET FOREIGN_KEY_CHECKS = 1;
