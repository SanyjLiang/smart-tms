-- ========================================================
-- 司机费用模块（tms-c4-driver）测试模拟数据
-- 适用数据库: test / zo_tms / smart_tms
-- 模块任务: 申请出车款、编辑出车款、编辑尿素费用
-- ========================================================

-- 1. 现金收入/出车款数据表 (t_car_cost_cash_receive)
INSERT INTO `t_car_cost_cash_receive` 
(`cash_receive_id`, `enterprise_id`, `waybill_id`, `driver_id`, `vehicle_id`, `amount`, `attachment`, `remark`, `audit_status`, `audit_remark`, `create_user_id`, `create_user_name`, `create_user_type`, `create_user_type_desc`, `create_time`, `update_time`) 
VALUES 
(1, 1, 1, 1, 2, 800.0000, 'pr/car-cost/cash_receive_1.png', '洛阳-郑州干线出车备用金', 1, NULL, 1, '陈志', 2, '司机', NOW(), NOW()),
(2, 1, 4, 1, 2, 1200.0000, 'pr/car-cost/cash_receive_2.png', '洛阳-西安长途出车款', 2, '审核通过，已打款', 1, '陈志', 2, '司机', NOW(), NOW()),
(3, 1, 9, 7, 6, 600.0000, 'pr/car-cost/cash_receive_3.png', '洛阳短驳出车款', 1, NULL, 7, '张无忌', 2, '司机', NOW(), NOW())
ON DUPLICATE KEY UPDATE amount=VALUES(amount), remark=VALUES(remark);

-- 2. 尿素费用支出表 (t_car_cost_urea_pay)
INSERT INTO `t_car_cost_urea_pay` 
(`urea_pay_id`, `enterprise_id`, `waybill_id`, `driver_id`, `vehicle_id`, `oil_card_id`, `category_id`, `cost_type`, `category_name`, `pay_mode`, `amount`, `attachment`, `remark`, `audit_status`, `audit_remark`, `create_user_id`, `create_user_name`, `create_user_type`, `create_user_type_desc`, `create_time`, `update_time`) 
VALUES 
(1, 1, 1, 1, 2, NULL, 25, 40, '现金支付', 1, 150.0000, 'pr/car-cost/urea_1.png', '连霍高速服务区加注车用尿素2桶', 1, NULL, 1, '陈志', 2, '司机', NOW(), NOW()),
(2, 1, 2, 4, 5, NULL, 25, 40, '现金支付', 1, 180.0000, 'pr/car-cost/urea_2.png', '服务区加注尿素', 2, '审核通过', 4, '王长顺', 2, '司机', NOW(), NOW())
ON DUPLICATE KEY UPDATE amount=VALUES(amount), remark=VALUES(remark);

-- 3. 自有车费用汇总列表 (t_car_cost_tabulation)
-- module_type: 1-出车款现金申请, 3-现金支出, 6-尿素支出
INSERT INTO `t_car_cost_tabulation` 
(`tabulation_id`, `enterprise_id`, `waybill_id`, `module_id`, `module_type`, `amount`, `audit_status`, `audit_remark`, `driver_id`, `vehicle_id`, `category_id`, `oil_card_id`, `create_user_type`, `create_user_type_desc`, `create_time`, `update_time`) 
VALUES 
(2, 1, 1, 1, 1, 800.00, 1, NULL, 1, 2, NULL, NULL, 2, '司机', NOW(), NOW()),
(3, 1, 1, 1, 6, 150.00, 1, NULL, 1, 2, 25, NULL, 2, '司机', NOW(), NOW())
ON DUPLICATE KEY UPDATE amount=VALUES(amount);
