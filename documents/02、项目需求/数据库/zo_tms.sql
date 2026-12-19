-- Create DataBase
DROP DATABASE IF EXISTS `zo_tms`;
CREATE DATABASE `zo_tms`;

-- Change DataBase
USE `zo_tms`;
SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

CREATE TABLE `t_area` (
  `area_code` int unsigned NOT NULL COMMENT '地区编码',
  `parent_code` int unsigned NOT NULL COMMENT '父级编码',
  `area_name` varchar(20) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '地区名称',
  `full_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '地区全称',
  `depth` tinyint unsigned NOT NULL COMMENT '地区层级 1省 2市 3县区',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`area_code`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='公用服务-地区数据表';

CREATE TABLE `t_asset` (
  `asset_id` bigint unsigned NOT NULL COMMENT '资产ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `category_id` bigint unsigned NOT NULL COMMENT '所属分类',
  `asset_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '资产编号',
  `asset_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '资产名称',
  `source_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '资产来源',
  `brand` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '品牌',
  `model` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '规格型号',
  `serial_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '设备序列号',
  `unit` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '单位',
  `location_id` bigint unsigned NOT NULL COMMENT '存放位置',
  `supplier_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '供应商',
  `month_count` int DEFAULT '0' COMMENT '使用期限',
  `department_id` bigint unsigned DEFAULT NULL COMMENT '使用部门 ',
  `user_id` bigint unsigned DEFAULT NULL COMMENT '使用人',
  `purchase_time` datetime DEFAULT NULL COMMENT '购买时间',
  `price` decimal(15,4) NOT NULL DEFAULT '0.0000' COMMENT '购买价格',
  `residual_value_rate` decimal(3,0) NOT NULL DEFAULT '0' COMMENT '残值率',
  `expire_time` datetime DEFAULT NULL COMMENT '过期时间',
  `supplier_contact_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '供应商联系人',
  `supplier_contact_phone` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '供应商联系人电话',
  `manager_id` bigint unsigned DEFAULT NULL COMMENT '负责人',
  `repair_expire_time` datetime DEFAULT NULL COMMENT '维保到期日',
  `supplier_remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '维保说明',
  `attachment` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '物品照片',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `status` int DEFAULT NULL COMMENT '状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`asset_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_location_id` (`location_id`) USING BTREE,
  KEY `idx_category_id` (`category_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产';

CREATE TABLE `t_asset_allocation` (
  `allocation_id` bigint unsigned NOT NULL COMMENT '调拨ID',
  `allocation_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '调拨编号',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `status` int NOT NULL COMMENT '状态',
  `from_location_id` bigint unsigned NOT NULL COMMENT '调出位置',
  `to_location_id` bigint unsigned NOT NULL COMMENT '调入位置',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`allocation_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_from_location_id` (`from_location_id`) USING BTREE,
  KEY `idx_to_location_id` (`to_location_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-调拨表';

CREATE TABLE `t_asset_allocation_item` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `allocation_id` bigint unsigned NOT NULL COMMENT 'ID',
  `asset_id` bigint unsigned NOT NULL COMMENT '资产ID',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE,
  KEY `idx_allocation_id` (`allocation_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-调拨明细表';

CREATE TABLE `t_asset_borrow_back` (
  `borrow_back_id` bigint unsigned NOT NULL COMMENT '领用ID',
  `borrow_back_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '领用编号',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '领用公司',
  `department_id` bigint unsigned NOT NULL COMMENT '领用部门',
  `user_id` bigint unsigned NOT NULL COMMENT '领用人',
  `use_time` datetime NOT NULL COMMENT '领用日期',
  `back_time` datetime DEFAULT NULL COMMENT '归还日期',
  `type` int NOT NULL COMMENT '类型',
  `status` int NOT NULL COMMENT '类型',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`borrow_back_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_department_id` (`department_id`) USING BTREE,
  KEY `idx_type` (`type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-领用归还表';

CREATE TABLE `t_asset_borrow_back_item` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `borrow_back_id` bigint unsigned NOT NULL COMMENT 'ID',
  `asset_id` bigint unsigned NOT NULL COMMENT '资产ID',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE,
  KEY `idx_borrow_back_id` (`borrow_back_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-领用归还明细表';

CREATE TABLE `t_asset_check` (
  `check_id` bigint unsigned NOT NULL COMMENT '盘点ID',
  `check_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '盘点编号',
  `check_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '盘点名称',
  `check_type` int NOT NULL COMMENT '盘点类型',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `location_id` bigint unsigned NOT NULL COMMENT '盘点位置',
  `complete_flag` tinyint NOT NULL DEFAULT '0' COMMENT '完成状态',
  `complete_time` datetime DEFAULT NULL COMMENT '完成时间',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`check_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_check_type` (`check_type`) USING BTREE,
  KEY `idx_location_id` (`location_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-盘点表';

CREATE TABLE `t_asset_check_employee` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `check_id` bigint unsigned NOT NULL COMMENT '盘点 ID ',
  `employee_id` bigint unsigned NOT NULL COMMENT '盘点人ID',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE,
  KEY `idx_check_id` (`check_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-盘点人表';

CREATE TABLE `t_asset_check_item` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `check_id` bigint unsigned NOT NULL COMMENT '盘点ID',
  `asset_id` bigint unsigned NOT NULL COMMENT '资产ID',
  `employee_id` bigint unsigned DEFAULT NULL COMMENT '员工ID',
  `status` int DEFAULT NULL COMMENT '状态',
  `check_time` datetime DEFAULT NULL COMMENT '盘点时间',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE,
  KEY `idx_check_id` (`check_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-盘点明细表';

CREATE TABLE `t_asset_depreciation` (
  `depreciation_id` bigint unsigned NOT NULL COMMENT '折旧ID',
  `depreciation_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '折旧编号',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `depreciation_date` datetime NOT NULL COMMENT '计提日期',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`depreciation_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-折旧表';

CREATE TABLE `t_asset_depreciation_item` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `depreciation_id` bigint unsigned NOT NULL COMMENT '折旧ID',
  `asset_id` bigint unsigned NOT NULL COMMENT '资产ID',
  `price` decimal(20,4) NOT NULL COMMENT '购买价格',
  `initial_depreciation_amount` decimal(20,4) NOT NULL COMMENT '期初折旧金额',
  `depreciation_amount` decimal(20,4) NOT NULL COMMENT '本次折旧金额',
  `month_residual_value_rate` decimal(20,4) NOT NULL COMMENT '月折旧率',
  `ending_depreciation_amount` decimal(20,4) NOT NULL COMMENT '期末折旧金额',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE,
  KEY `idx_purchase_id` (`depreciation_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-折旧明细表';

CREATE TABLE `t_asset_purchase` (
  `purchase_id` bigint unsigned NOT NULL COMMENT '采购ID',
  `purchase_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '采购编号',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `source_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '资产来源',
  `status` int DEFAULT NULL COMMENT '状态',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`purchase_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-采购表';

CREATE TABLE `t_asset_purchase_item` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `purchase_id` bigint unsigned NOT NULL COMMENT '采购ID',
  `asset_id` bigint unsigned NOT NULL COMMENT '资产ID',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE,
  KEY `idx_purchase_id` (`purchase_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-采购明细表';

CREATE TABLE `t_asset_repair` (
  `repair_id` bigint unsigned NOT NULL,
  `repair_code` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '维修单号',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `repair_company` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '维修厂家',
  `status` int DEFAULT NULL COMMENT '单据状态',
  `business_date` date NOT NULL COMMENT '业务日期',
  `content` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '维修内容',
  `apply_user_id` bigint unsigned NOT NULL COMMENT '申请维修人员',
  `repair_cost` decimal(10,2) DEFAULT NULL COMMENT '维修花费',
  `remark` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '备注',
  `mountings_files` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '维修配件附件',
  `invoice_files` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '发票',
  `create_time` datetime DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`repair_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-维修登记';

CREATE TABLE `t_asset_repair_relate_asset` (
  `repair_id` bigint unsigned NOT NULL,
  `asset_id` bigint unsigned NOT NULL,
  `asset_status` int NOT NULL,
  UNIQUE KEY `union_primary` (`repair_id`,`asset_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-维修关联资产';

CREATE TABLE `t_asset_requisition_revert` (
  `requisition_revert_id` bigint unsigned NOT NULL COMMENT '领用ID',
  `requisition_revert_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '领用编号',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '领用公司',
  `department_id` bigint unsigned NOT NULL COMMENT '领用部门',
  `user_id` bigint unsigned NOT NULL COMMENT '领用人',
  `location_id` bigint unsigned DEFAULT NULL COMMENT '领用后存放位置',
  `use_time` datetime NOT NULL COMMENT '领用日期',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `status` int NOT NULL COMMENT '状态',
  `type` int NOT NULL COMMENT '类型',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`requisition_revert_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_department_id` (`department_id`) USING BTREE,
  KEY `idx_location_id` (`location_id`) USING BTREE,
  KEY `idx_user_id` (`user_id`) USING BTREE,
  KEY `idx_type` (`type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-领用表';

CREATE TABLE `t_asset_requisition_revert_item` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `requisition_revert_id` bigint unsigned NOT NULL COMMENT '领用ID',
  `asset_id` bigint unsigned NOT NULL COMMENT '资产ID',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-领用明细表';

CREATE TABLE `t_asset_scrap` (
  `scrap_id` bigint unsigned NOT NULL,
  `scrap_code` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '报废单号',
  `status` int DEFAULT NULL COMMENT '状态',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `scrap_time` datetime NOT NULL COMMENT '报废时间',
  `scrap_explain` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '报废说明',
  `apply_user_id` bigint unsigned DEFAULT NULL COMMENT '申请人',
  `create_time` datetime DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`scrap_id`) USING BTREE,
  KEY `index_apply_user` (`apply_user_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-报废表';

CREATE TABLE `t_asset_scrap_relate_asset` (
  `scrap_id` bigint unsigned NOT NULL,
  `asset_id` bigint unsigned NOT NULL,
  UNIQUE KEY `union_primary` (`scrap_id`,`asset_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-报废关联资产';

CREATE TABLE `t_asset_transfer` (
  `transfer_id` bigint unsigned NOT NULL COMMENT '转移ID',
  `transfer_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '转移编号',
  `status` int NOT NULL COMMENT '状态',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '转出公司',
  `from_location_id` bigint unsigned NOT NULL COMMENT '转出位置',
  `to_location_id` bigint unsigned NOT NULL COMMENT '转入公司',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`transfer_id`) USING BTREE,
  KEY `idx_from_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_from_location_id` (`from_location_id`) USING BTREE,
  KEY `idx_to_location_id` (`to_location_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-转移表';

CREATE TABLE `t_asset_transfer_item` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `transfer_id` bigint unsigned NOT NULL COMMENT '转移ID',
  `asset_id` bigint unsigned NOT NULL COMMENT '资产ID',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE,
  KEY `idx_transfer_id` (`transfer_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='固定资产-转移明细表';

CREATE TABLE `t_bracket` (
  `bracket_id` bigint unsigned NOT NULL COMMENT '托架ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `business_mode` tinyint NOT NULL COMMENT '经营方式',
  `bracket_no` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '托架号',
  `manager_id` bigint unsigned DEFAULT NULL COMMENT '负责人',
  `shorthand_code` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '速记码',
  `weight` decimal(9,2) DEFAULT '0.00' COMMENT '重量',
  `tonnage` decimal(9,2) DEFAULT NULL COMMENT '载重',
  `type` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '型号',
  `nature` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '使用性质',
  `driving_license_pic` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '行驶证照片',
  `driving_license_attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '行驶证附件',
  `issuing_organizations` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '发证机关',
  `register_time` datetime DEFAULT NULL COMMENT '注册日期',
  `issue_time` datetime DEFAULT NULL COMMENT '发证日期',
  `expire_time` datetime DEFAULT NULL COMMENT '到期日期',
  `driving_license_ectype_pic` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '行驶证副本',
  `driving_license_ectype_attachment` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '行驶证副本附件',
  `audit_status` int NOT NULL DEFAULT '1' COMMENT '审核状态1待审核 2审核通过 3驳回',
  `audit_remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '审核备注',
  `owner` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '所属人',
  `owner_type` int DEFAULT NULL COMMENT '所属人性质',
  `address` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '住址',
  `vin` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '车辆识别代码',
  `plate_color_code` int DEFAULT NULL COMMENT '车牌颜色代码',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名称',
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人ID',
  `update_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`bracket_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='托架表';

CREATE TABLE `t_car_cost_basic_info` (
  `basic_info_id` bigint unsigned NOT NULL COMMENT '自有车基本信息ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单ID',
  `high_speed_mileage` decimal(20,2) NOT NULL DEFAULT '0.00' COMMENT '高速里程',
  `low_speed_mileage` decimal(20,2) NOT NULL DEFAULT '0.00' COMMENT '低速里程',
  `gps_mileage` decimal(20,2) NOT NULL DEFAULT '0.00' COMMENT 'GPS里程',
  `oil_consumption` decimal(20,2) NOT NULL DEFAULT '0.00' COMMENT '用油量-升数',
  `commission_salary` decimal(20,4) NOT NULL COMMENT '工资板块-提成工资',
  `basic_salary` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '工资板块-基本工资',
  `allowance` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '工资板块-补助',
  `attendance_days` smallint NOT NULL DEFAULT '0' COMMENT '工资板块-出勤天数',
  `salary_total` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '合计',
  `confirm_flag` tinyint NOT NULL DEFAULT '0' COMMENT '确认状态',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`basic_info_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='自有车-基本信息';

CREATE TABLE `t_car_cost_cash_initial_end` (
  `cash_initial_end_id` bigint unsigned NOT NULL COMMENT '现金期初期末ID',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单ID',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `initial_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '期初金额',
  `end_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '期末金额',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`cash_initial_end_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='自有车-现金期初期末';

CREATE TABLE `t_car_cost_cash_pay` (
  `cash_pay_id` bigint unsigned NOT NULL COMMENT '现金支出ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `waybill_id` bigint unsigned DEFAULT NULL COMMENT '运单ID',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `category_id` bigint unsigned NOT NULL COMMENT '分类ID',
  `cost_type` tinyint NOT NULL COMMENT '费用类型',
  `category_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '分类名字',
  `pay_mode` tinyint(1) NOT NULL COMMENT '支付方式',
  `amount` decimal(20,4) NOT NULL COMMENT '支出金额',
  `attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `audit_status` tinyint NOT NULL COMMENT '审核状态',
  `audit_remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '审核备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名字',
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`cash_pay_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='自有车-现金支出';

CREATE TABLE `t_car_cost_cash_receive` (
  `cash_receive_id` bigint unsigned NOT NULL COMMENT '现金收入ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `waybill_id` bigint unsigned DEFAULT NULL COMMENT '运单ID',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `amount` decimal(20,4) NOT NULL COMMENT '收入金额',
  `attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `audit_status` tinyint NOT NULL COMMENT '审核状态',
  `audit_remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '审核备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名字',
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`cash_receive_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='自有车-现金收入';

CREATE TABLE `t_car_cost_category` (
  `category_id` bigint unsigned NOT NULL COMMENT '分类ID',
  `cost_type` tinyint NOT NULL COMMENT '费用类型 10、现金 20、油费 30、ETC 40、尿素',
  `category_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '分类名称',
  `pay_mode` tinyint(1) NOT NULL COMMENT '支付方式 1、现金 2、油卡 3、ETC卡',
  `sort` int NOT NULL COMMENT '排序',
  `deleted_flag` tinyint NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`category_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='自有车费用-支出费用分类';

CREATE TABLE `t_car_cost_etc_pay` (
  `etc_pay_id` bigint unsigned NOT NULL COMMENT 'ETC支出ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `waybill_id` bigint unsigned DEFAULT NULL COMMENT '运单ID',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `category_id` bigint unsigned NOT NULL COMMENT '分类ID',
  `cost_type` tinyint NOT NULL COMMENT '费用类型',
  `category_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '分类名字',
  `pay_mode` tinyint(1) NOT NULL COMMENT '支付方式',
  `amount` decimal(20,4) NOT NULL COMMENT '支出金额',
  `attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `audit_status` tinyint NOT NULL COMMENT '审核状态',
  `audit_remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '审核备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名字',
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `etc_id` bigint unsigned DEFAULT NULL COMMENT 'etcID先放着不用',
  PRIMARY KEY (`etc_pay_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='自有车-ETC支出';

CREATE TABLE `t_car_cost_oil_card_initial_end` (
  `oil_card_initial_end_id` bigint unsigned NOT NULL COMMENT '油卡期初期末ID',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单ID',
  `oil_card_id` bigint unsigned NOT NULL COMMENT '油卡ID',
  `initial_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '期初',
  `end_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '期末',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`oil_card_initial_end_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='自有车-油卡期初期末';

CREATE TABLE `t_car_cost_oil_card_receive` (
  `oil_card_receive_id` bigint unsigned NOT NULL COMMENT '油卡收入ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `waybill_id` bigint unsigned DEFAULT NULL COMMENT '运单ID',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `oil_card_id` bigint unsigned NOT NULL COMMENT '油卡ID',
  `amount` decimal(20,4) NOT NULL COMMENT '收入金额',
  `attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `audit_status` tinyint NOT NULL COMMENT '审核状态',
  `audit_remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '审核备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名字',
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`oil_card_receive_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='自有车-油卡收入';

CREATE TABLE `t_car_cost_oil_pay` (
  `oil_pay_id` bigint unsigned NOT NULL COMMENT '油费支出ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `waybill_id` bigint unsigned DEFAULT NULL COMMENT '运单ID',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `oil_card_id` bigint unsigned DEFAULT NULL COMMENT '油卡ID',
  `fuel_type` bigint unsigned NOT NULL COMMENT '燃料类型',
  `category_id` bigint unsigned NOT NULL COMMENT '分类ID',
  `cost_type` tinyint NOT NULL COMMENT '费用类型',
  `category_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '分类名字',
  `pay_mode` tinyint(1) NOT NULL COMMENT '支付方式',
  `amount` decimal(20,4) NOT NULL COMMENT '支出金额',
  `oil_consumption` decimal(20,2) DEFAULT NULL COMMENT '升数',
  `attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `audit_status` tinyint NOT NULL COMMENT '审核状态',
  `audit_remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '审核备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名字',
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`oil_pay_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='自有车-油费支出';

CREATE TABLE `t_car_cost_tabulation` (
  `tabulation_id` bigint unsigned NOT NULL COMMENT '自有车费用列表ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `waybill_id` bigint unsigned DEFAULT NULL COMMENT '运单ID',
  `module_id` bigint unsigned NOT NULL COMMENT '自有车模块ID',
  `module_type` tinyint NOT NULL COMMENT '自有车模块类型 1、现金申请 2、油卡充值 3、现金支出 4、油费支出 5、ETC支出 6、尿素支出',
  `amount` decimal(20,2) NOT NULL COMMENT '金额',
  `audit_status` tinyint NOT NULL COMMENT '审核状态',
  `audit_remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '审核备注',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `category_id` bigint unsigned DEFAULT NULL COMMENT '分类ID',
  `oil_card_id` bigint unsigned DEFAULT NULL COMMENT '油卡ID',
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`tabulation_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='自有车-费用列表';

CREATE TABLE `t_car_cost_urea_pay` (
  `urea_pay_id` bigint unsigned NOT NULL COMMENT '油费支出ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `waybill_id` bigint unsigned DEFAULT NULL COMMENT '运单ID',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `oil_card_id` bigint unsigned DEFAULT NULL COMMENT '油卡ID',
  `category_id` bigint unsigned NOT NULL COMMENT '分类ID',
  `cost_type` tinyint NOT NULL COMMENT '费用类型',
  `category_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '分类名字',
  `pay_mode` tinyint(1) NOT NULL COMMENT '支付方式',
  `amount` decimal(20,4) NOT NULL COMMENT '支出金额',
  `attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `audit_status` tinyint NOT NULL COMMENT '审核状态',
  `audit_remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '审核备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名字',
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`urea_pay_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='自有车-尿素支出';

CREATE TABLE `t_category` (
  `category_id` bigint unsigned NOT NULL COMMENT '分类id',
  `category_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '分类名称',
  `category_type` smallint NOT NULL COMMENT '分类类型 1、固定资产分类 2、耗材分类',
  `parent_id` bigint unsigned NOT NULL COMMENT '父级id',
  `sort` int NOT NULL DEFAULT '0' COMMENT '排序',
  `disabled_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否禁用',
  `deleted_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否删除',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`category_id`) USING BTREE,
  KEY `idx_parent_id` (`parent_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='资产分类';

CREATE TABLE `t_change_log` (
  `change_log_id` bigint unsigned NOT NULL COMMENT '更新日志id',
  `version` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '版本',
  `type` int NOT NULL COMMENT '更新类型:[1:特大版本功能更新;2:功能更新;3:bug修复]',
  `publish_author` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '发布人',
  `public_date` date NOT NULL COMMENT '发布日期',
  `content` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '更新内容',
  `link` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci COMMENT '跳转链接',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`change_log_id`) USING BTREE,
  UNIQUE KEY `version_unique` (`version`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='系统更新日志';

CREATE TABLE `t_code_generator_config` (
  `table_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '表名',
  `basic` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci COMMENT '基础命名信息',
  `fields` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci COMMENT '字段列表',
  `insert_and_update` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci COMMENT '新建、修改',
  `delete_info` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci COMMENT '删除',
  `query_fields` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci COMMENT '查询',
  `table_fields` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci COMMENT '列表',
  `detail` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci COMMENT '详情',
  `create_time` datetime DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`table_name`) USING BTREE,
  UNIQUE KEY `table_unique` (`table_name`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='代码生成器的每个表的配置';

CREATE TABLE `t_consumables` (
  `consumables_id` bigint unsigned NOT NULL COMMENT '唯一ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `category_id` bigint unsigned NOT NULL COMMENT '所属分类',
  `consumables_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '耗材编号',
  `consumables_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '耗材名称',
  `stock_warning_value` int DEFAULT NULL COMMENT '库存预警值',
  `attachment` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '物品照片',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`consumables_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_category_id` (`category_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='低值易耗品';

CREATE TABLE `t_consumables_check` (
  `check_id` bigint unsigned NOT NULL COMMENT '盘点ID',
  `check_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '盘点编号',
  `check_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '盘点名称',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `location_id` bigint unsigned NOT NULL COMMENT '盘点位置',
  `complete_flag` tinyint NOT NULL DEFAULT '0' COMMENT '完成状态',
  `complete_time` datetime DEFAULT NULL COMMENT '完成时间',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`check_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_location_id` (`location_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='耗材-盘点表';

CREATE TABLE `t_consumables_check_employee` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `check_id` bigint unsigned NOT NULL COMMENT '盘点 ID ',
  `employee_id` bigint unsigned NOT NULL COMMENT '盘点人ID',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE,
  KEY `idx_check_id` (`check_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='耗材-盘点人表';

CREATE TABLE `t_consumables_check_item` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `check_id` bigint unsigned NOT NULL COMMENT '盘点ID',
  `consumables_id` bigint unsigned NOT NULL COMMENT '耗材ID',
  `employee_id` bigint unsigned DEFAULT NULL COMMENT '员工ID',
  `count` int NOT NULL DEFAULT '0' COMMENT '盘点数量',
  `status` int DEFAULT NULL COMMENT '状态',
  `check_time` datetime DEFAULT NULL COMMENT '盘点时间',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE,
  KEY `idx_check_id` (`check_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='耗材-盘点明细表';

CREATE TABLE `t_consumables_purchase` (
  `purchase_id` bigint unsigned NOT NULL COMMENT '采购ID',
  `purchase_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '采购编号',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `location_id` bigint unsigned NOT NULL COMMENT '所属位置',
  `source_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '资产来源',
  `status` int DEFAULT NULL COMMENT '状态',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`purchase_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='耗材-采购表';

CREATE TABLE `t_consumables_purchase_item` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `purchase_id` bigint unsigned NOT NULL COMMENT '采购ID',
  `consumables_id` bigint unsigned NOT NULL COMMENT '资产ID',
  `price` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '采购价格',
  `count` int NOT NULL DEFAULT '0' COMMENT '采购数量',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE,
  KEY `idx_purchase_id` (`purchase_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='耗材-采购明细表';

CREATE TABLE `t_consumables_requisition` (
  `requisition_id` bigint unsigned NOT NULL COMMENT '领用ID',
  `requisition_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '领用编号',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '领用公司',
  `location_id` bigint unsigned NOT NULL COMMENT '所属位置',
  `department_id` bigint unsigned NOT NULL COMMENT '领用部门',
  `user_id` bigint unsigned NOT NULL COMMENT '领用人',
  `use_time` datetime NOT NULL COMMENT '领用日期',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`requisition_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_department_id` (`department_id`) USING BTREE,
  KEY `idx_user_id` (`user_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='耗材-领用表';

CREATE TABLE `t_consumables_requisition_item` (
  `item_id` bigint unsigned NOT NULL COMMENT 'ID',
  `requisition_id` bigint unsigned NOT NULL COMMENT '领用ID',
  `consumables_id` bigint unsigned NOT NULL COMMENT '易耗品ID',
  `count` int NOT NULL DEFAULT '0' COMMENT '领用数量',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`item_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='耗材-领用明细表';

CREATE TABLE `t_consumables_stock` (
  `id` bigint unsigned NOT NULL COMMENT '唯一ID',
  `consumables_id` bigint unsigned NOT NULL COMMENT '易耗品ID',
  `location_id` bigint unsigned NOT NULL COMMENT '所属位置',
  `average_price` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '单价',
  `stock_count` int NOT NULL DEFAULT '0' COMMENT '库存',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`id`) USING BTREE,
  UNIQUE KEY `uk_consumables_location` (`consumables_id`,`location_id`) USING BTREE,
  KEY `idx_location_id` (`location_id`) USING BTREE,
  KEY `idx_consumables_id` (`consumables_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='耗材-库存表';

CREATE TABLE `t_consumables_stock_record` (
  `id` bigint unsigned NOT NULL COMMENT '主键id',
  `consumables_id` bigint unsigned NOT NULL COMMENT '耗材 ID',
  `location_id` bigint unsigned NOT NULL COMMENT '所属位置',
  `record_type` tinyint NOT NULL COMMENT '变更类型',
  `order_id` bigint unsigned NOT NULL COMMENT '单据id',
  `order_no` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '单据编码',
  `before_count` int NOT NULL DEFAULT '0' COMMENT '变动前库存数量',
  `change_count` int NOT NULL DEFAULT '0' COMMENT '变动库存数量',
  `after_count` int NOT NULL DEFAULT '0' COMMENT '变动后库存数量',
  `before_average_price` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '变动前平均采购价',
  `price` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '本次采购单价',
  `after_average_price` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '变动后平均采购价',
  `remark` varchar(5000) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人id',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '创建人名称',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '添加时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '修改时间',
  PRIMARY KEY (`id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='耗材-库存变动记录';

CREATE TABLE `t_contact_customer` (
  `contact_id` bigint unsigned NOT NULL COMMENT '主键',
  `contact_name` varchar(64) NOT NULL DEFAULT '' COMMENT '联系人',
  `contact_phone` varchar(32) NOT NULL DEFAULT '' COMMENT '联系电话',
  `contact_content` varchar(500) NOT NULL COMMENT '留言内容',
  `create_user_id` bigint unsigned NOT NULL DEFAULT '0' COMMENT '提交人ID',
  `create_user_name` varchar(50) NOT NULL DEFAULT '' COMMENT '提交人名称',
  `create_user_type` tinyint NOT NULL DEFAULT '0' COMMENT '提交人类型',
  `create_user_type_desc` varchar(100) NOT NULL DEFAULT '' COMMENT '提交人类型描述',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`contact_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='联系客服留言';

CREATE TABLE `t_contract` (
  `contract_id` bigint unsigned NOT NULL COMMENT '合同ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业ID',
  `contract_code` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '合同编号',
  `contract_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '合同名称',
  `contract_type` int NOT NULL COMMENT '合同类型',
  `expiration_date` datetime DEFAULT NULL COMMENT '到期日期',
  `template_id` bigint unsigned DEFAULT NULL COMMENT '模板ID',
  `responsible_user_id` bigint unsigned DEFAULT NULL COMMENT '合同负责人',
  `sign_type` int NOT NULL COMMENT '合同签署类型 线上/线下',
  `contract_file` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '合同文件',
  `online_contract_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '线上签署合同ID',
  `signer_type` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '签署人类型（货主/车队/司机）\n',
  `signer_accounts_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '签署人账号ID（第三方）',
  `signer_belong_id` bigint unsigned DEFAULT NULL COMMENT '签署人归属ID（货主/车队/司机）',
  `order_id` bigint unsigned DEFAULT NULL COMMENT '订单ID',
  `order_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '订单编号',
  `waybill_id` bigint unsigned DEFAULT NULL COMMENT '运单ID',
  `waybill_number` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '运单号',
  `status` int NOT NULL COMMENT '合同状态 0、待签署 1、已签署 2、已作废',
  `remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `update_user_id` bigint unsigned NOT NULL COMMENT '更新人ID',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`contract_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='合同管理';

CREATE TABLE `t_contract_org` (
  `contract_org_id` bigint unsigned NOT NULL COMMENT '合同签署人ID',
  `contract_id` bigint unsigned NOT NULL COMMENT '合同ID',
  `account` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '个人手机号、邮箱或机构名称',
  `cert_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '组织机构证件号',
  `cert_type` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '组织机构证件类型',
  `legal_rep_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '法定代表人姓名',
  `legal_rep_cert_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '法定代表人证件号',
  `legal_rep_cert_type` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '法定代表人证件类型',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`contract_org_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='合同签署企业信息';

CREATE TABLE `t_contract_signer` (
  `contract_signer_id` bigint unsigned NOT NULL COMMENT '合同签署人ID',
  `contract_id` bigint unsigned NOT NULL COMMENT '合同ID',
  `account` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '手机号/邮箱',
  `name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '姓名',
  `cert_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '证件号',
  `cert_type` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '个人证件类型',
  `bank_card_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '银行卡号',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`contract_signer_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='合同签署人信息';

CREATE TABLE `t_contract_template` (
  `template_id` bigint unsigned NOT NULL,
  `template_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '模板名称',
  `template_content` longtext CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '模板内容',
  `disable_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '是否禁用',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '创建时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`template_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='合同模板';

CREATE TABLE `t_contract_type` (
  `contract_type_id` bigint unsigned NOT NULL,
  `name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '项目名称',
  `seq` int NOT NULL COMMENT '排序',
  `remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `template_id` bigint unsigned DEFAULT NULL COMMENT '合同模板id',
  `template_type` tinyint DEFAULT NULL COMMENT '合同模板类型 1、委托运输协议 5、公路运输合同 10、集装箱运输合同',
  `deleted_flag` int NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人id',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  PRIMARY KEY (`contract_type_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='合同类型';

CREATE TABLE `t_cost_item` (
  `cost_item_id` bigint unsigned NOT NULL,
  `name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '项目名称',
  `seq` int NOT NULL COMMENT '排序',
  `type` tinyint NOT NULL COMMENT '类型 1、应付 50、应收',
  `category` tinyint NOT NULL COMMENT '分类 1、运费 10、异常费用 15、油卡 100、其他',
  `remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `deleted_flag` int NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人id',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  PRIMARY KEY (`cost_item_id`) USING BTREE,
  KEY `idx_type` (`type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='费用项';

CREATE TABLE `t_data_tracer` (
  `data_tracer_id` bigint unsigned NOT NULL,
  `business_id` bigint unsigned NOT NULL COMMENT '各种单据的id',
  `business_type` int NOT NULL COMMENT '单据类型',
  `business_type_desc` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '单据类型 对应的中文',
  `operate_type` int NOT NULL COMMENT '操作类型',
  `operate_type_desc` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '操作类型 对应的中文',
  `operate_content` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci COMMENT '操作内容',
  `diff` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci COMMENT '不同点',
  `operator_id` bigint unsigned NOT NULL COMMENT '员工id',
  `operator_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '员工名称',
  `operator_type` int NOT NULL COMMENT '操作人类型',
  `operator_type_desc` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '操作人类型描述',
  `extra_data` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci COMMENT '额外信息',
  `ip` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `user_agent` varchar(2000) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`data_tracer_id`) USING BTREE,
  KEY `order_id_order_type` (`business_id`,`business_type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='各种单据操作记录';

CREATE TABLE `t_department` (
  `department_id` bigint unsigned NOT NULL COMMENT '部门主键id',
  `name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '部门名称',
  `manager_id` bigint unsigned DEFAULT NULL COMMENT '部门负责人id',
  `parent_id` bigint unsigned NOT NULL DEFAULT '0' COMMENT '部门的父级id',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `sort` int NOT NULL COMMENT '部门排序',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`department_id`) USING BTREE,
  KEY `parent_id` (`parent_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='部门';

CREATE TABLE `t_dict_key` (
  `dict_key_id` bigint unsigned NOT NULL,
  `key_code` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '编码',
  `key_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '名称',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '备注',
  `deleted_flag` tinyint NOT NULL DEFAULT '0' COMMENT '删除状态',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`dict_key_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='字典-key表';

CREATE TABLE `t_dict_value` (
  `dict_value_id` bigint unsigned NOT NULL,
  `dict_key_id` bigint unsigned NOT NULL,
  `value_code` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '编码',
  `value_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '名称',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '备注',
  `sort` int NOT NULL DEFAULT '0' COMMENT '排序',
  `deleted_flag` tinyint NOT NULL DEFAULT '0' COMMENT '删除状态',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`dict_value_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='字典-value表';

CREATE TABLE `t_ding_ding_config` (
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业ID',
  `corp_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '钉钉企业ID',
  `app_key` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '应用ID',
  `app_secret` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '应用secret',
  `aes_key` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '事件订阅加密key',
  `aes_token` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '时间订阅token',
  `department_id` bigint unsigned DEFAULT NULL COMMENT '钉钉企业对应的部门id',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  UNIQUE KEY `uk_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA企业-钉钉应用配置';

CREATE TABLE `t_ding_ding_department` (
  `id` bigint unsigned NOT NULL,
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业ID',
  `employee_id` bigint unsigned NOT NULL COMMENT '员工ID',
  `user_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '钉钉UserId',
  `union_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '钉钉用户唯一ID',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='钉钉用户关联表';

CREATE TABLE `t_ding_ding_employee` (
  `enterprise_employee_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `enterprise_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '订单ID',
  `employee_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '员工ID',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`enterprise_employee_id`) USING BTREE,
  UNIQUE KEY `uk_enterprise_employee` (`enterprise_id`,`employee_id`) USING BTREE,
  KEY `idx_employee_id` (`employee_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='钉钉员工关联表';

CREATE TABLE `t_ding_ding_event_record` (
  `record_id` bigint unsigned NOT NULL,
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业ID',
  `msg_signature` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '签名',
  `time_stamp` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '时间戳',
  `nonce` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '随机字符串',
  `request_body` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '请求内容',
  `remark` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '备注',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`record_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='钉钉事件订阅记录';

CREATE TABLE `t_driver` (
  `driver_id` bigint unsigned NOT NULL,
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `driver_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '司机姓名',
  `telephone` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '司机手机号',
  `business_mode` tinyint NOT NULL COMMENT '经营方式',
  `shorthand_code` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '速记码',
  `emergency_contact_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '紧急联系人姓名',
  `emergency_contact_phone` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '紧急联系人手机号',
  `home_address` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '家庭住址',
  `photo` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '照片',
  `national` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '民族',
  `gender` tinyint(1) DEFAULT '1' COMMENT '性别 0：女  1：男',
  `birthday` datetime DEFAULT NULL COMMENT '出生日期',
  `driving_license` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '身份证号',
  `id_card_front_pic` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '身份证国徽面图片',
  `id_card_back_pic` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '身份证人像面图片',
  `issue` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '签证机关',
  `id_card_endless_flag` tinyint(1) DEFAULT NULL COMMENT '身份证是否长期有效  0否  1是',
  `id_card_effective_start_date` datetime DEFAULT NULL COMMENT '身份证有效期开始日期',
  `id_card_effective_end_date` datetime DEFAULT NULL COMMENT '身份证有效期结束日期',
  `driving_license_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '驾驶证号',
  `driving_license_front_pic` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '驾驶证正本图',
  `driving_license_back_pic` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '驾驶证副本图',
  `license_first_get_date` datetime DEFAULT NULL COMMENT '首次驾照签发日期',
  `valid_period_from` datetime DEFAULT NULL COMMENT '驾驶证有效期自',
  `valid_period_to` datetime DEFAULT NULL COMMENT '驾驶证有效期至',
  `driving_license_endless_flag` tinyint(1) DEFAULT NULL COMMENT '驾驶证是否长期有效 0否1是',
  `vehicle_class` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '驾驶证准驾车型',
  `issuing_organizations` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '驾驶证发证机关',
  `qualification_certificate_pic` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '从业资格证图片',
  `qualification_certificate` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '从业资格证号',
  `qualification_certificate_start_date` datetime DEFAULT NULL COMMENT '从业资格证有效期自',
  `qualification_certificate_end_date` datetime DEFAULT NULL COMMENT '从业资格证有效期到',
  `manager_id` bigint unsigned DEFAULT NULL COMMENT '负责人ID',
  `remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '备注',
  `status` int NOT NULL DEFAULT '1' COMMENT '状态 1激活2禁用',
  `audit_status` tinyint NOT NULL DEFAULT '1' COMMENT '审核状态 1待审核  2审核通过  3审核驳回',
  `audit_remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT '0' COMMENT '审核备注',
  `id_card_license_status` tinyint(1) NOT NULL DEFAULT '0' COMMENT '身份证证到期状态(默认 0未到期  1已到期)',
  `last_login_time` datetime DEFAULT NULL COMMENT '最后登录时间',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL,
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人ID',
  `update_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`driver_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='司机表';

CREATE TABLE `t_driver_balance` (
  `driver_balance_id` bigint unsigned NOT NULL,
  `enterprise_id` bigint unsigned NOT NULL,
  `driver_id` bigint unsigned NOT NULL,
  `balance` decimal(10,2) NOT NULL DEFAULT '0.00',
  `update_version` int NOT NULL DEFAULT '0',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`driver_balance_id`) USING BTREE,
  UNIQUE KEY `uk_enterprise_driver` (`enterprise_id`,`driver_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='司机余额';

CREATE TABLE `t_driver_balance_record` (
  `driver_balance_record_id` bigint unsigned NOT NULL,
  `balance_id` bigint unsigned NOT NULL COMMENT '余额Id',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机Id',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `trade_type` tinyint NOT NULL COMMENT '交易类型',
  `trade_type_desc` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '交易类型描述',
  `trade_content` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '交易内容',
  `relate_order_id` bigint unsigned DEFAULT NULL COMMENT '关联单据id',
  `income_flag` tinyint NOT NULL DEFAULT '0' COMMENT '收入标识',
  `before_balance` decimal(10,2) NOT NULL COMMENT '变动前金额',
  `change_balance` decimal(10,2) NOT NULL COMMENT '变动金额',
  `after_balance` decimal(10,2) NOT NULL COMMENT '变动后金额',
  `remark` varchar(5000) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`driver_balance_record_id`) USING BTREE,
  KEY `idx_balance_id` (`balance_id`) USING BTREE,
  KEY `idx_driver_id` (`driver_id`) USING BTREE,
  KEY `idx_trade_type` (`trade_type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='司机余额变动记录';

CREATE TABLE `t_driver_bank` (
  `bank_id` bigint unsigned NOT NULL,
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `bank_type` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '银行类型',
  `bank_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '银行名称',
  `bank_branch_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '支行名称',
  `account_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '开户名',
  `bank_account` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '银行账号',
  `bank_card_front_attachment` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `default_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '默认状态',
  `taxpayer_flag` tinyint(1) DEFAULT '0' COMMENT '是否为纳税人信息',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL,
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`bank_id`) USING BTREE,
  KEY `idx_driver_id` (`driver_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='司机的银行信息';

CREATE TABLE `t_driver_enterprise` (
  `driver_enterprise_id` bigint unsigned NOT NULL COMMENT 'ID',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业ID',
  `business_mode` tinyint NOT NULL COMMENT '经营方式',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`driver_enterprise_id`) USING BTREE,
  UNIQUE KEY `uk_driver_id` (`driver_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='司机企业';

CREATE TABLE `t_driver_tax_register` (
  `bank_id` bigint unsigned NOT NULL,
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '姓名',
  `id_card` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '纳税人身份证号',
  `phone` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '纳税人手机号',
  `address` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '纳税人地址',
  `id_card_front_attachment` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '纳税人身份证正面',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`bank_id`) USING BTREE,
  KEY `idx_driver_id` (`driver_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='司机的税务登记';

CREATE TABLE `t_driver_vehicle` (
  `driver_vehicle_id` bigint unsigned NOT NULL COMMENT '司机车辆ID',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`driver_vehicle_id`) USING BTREE,
  UNIQUE KEY `uk_driver_vehicle_id` (`driver_id`,`vehicle_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='司机车辆关联表';

CREATE TABLE `t_employee` (
  `employee_id` bigint unsigned NOT NULL COMMENT '主键',
  `login_name` varchar(30) CHARACTER SET utf8 COLLATE utf8_general_ci NOT NULL COMMENT '登录帐号',
  `login_pwd` varchar(255) CHARACTER SET utf8 COLLATE utf8_general_ci NOT NULL COMMENT '登录密码',
  `actual_name` varchar(30) CHARACTER SET utf8 COLLATE utf8_general_ci NOT NULL COMMENT '员工名称',
  `gender` tinyint(1) NOT NULL DEFAULT '0' COMMENT '性别 0男 1女 2其他',
  `phone` varchar(15) CHARACTER SET utf8 COLLATE utf8_general_ci DEFAULT NULL COMMENT '手机号码',
  `department_id` bigint unsigned NOT NULL COMMENT '部门id',
  `enterprise_id` bigint unsigned NOT NULL DEFAULT '0' COMMENT '企业id',
  `data_scope_level` tinyint NOT NULL DEFAULT '0' COMMENT '数据范围等级',
  `last_edit_pwd_date` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '上次修改密码时间',
  `disabled_flag` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '是否被禁用 0否1是',
  `leave_flag` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '离职状态 0否1是',
  `deleted_flag` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '是否删除0否 1是',
  `administrator_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否为超级管理员: 0 不是，1是',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '备注',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`employee_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='员工表';

CREATE TABLE `t_employee_menu` (
  `employee_menu_id` bigint unsigned NOT NULL COMMENT '主键id',
  `employee_id` bigint unsigned NOT NULL COMMENT '员工id',
  `menu_id` bigint unsigned NOT NULL COMMENT '菜单id',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`employee_menu_id`) USING BTREE,
  KEY `idx_employee_id` (`employee_id`) USING BTREE,
  KEY `idx_menu_id` (`update_time`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='员工-菜单';

CREATE TABLE `t_employee_sales_target` (
  `target_id` bigint unsigned NOT NULL,
  `enterprise_id` bigint unsigned DEFAULT NULL COMMENT '企业ID',
  `employee_id` bigint unsigned NOT NULL COMMENT '员工id',
  `year` smallint unsigned NOT NULL COMMENT '年份',
  `month` tinyint unsigned NOT NULL COMMENT '月份',
  `target` decimal(10,2) unsigned NOT NULL COMMENT '目标',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL,
  `update_name` varchar(30) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`target_id`) USING BTREE,
  UNIQUE KEY `uk_employee_id_year_month` (`enterprise_id`,`year`,`month`,`employee_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='员工业绩目标';

CREATE TABLE `t_esign_notice_record` (
  `record_id` bigint unsigned NOT NULL,
  `action` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '事件名称',
  `action_desc` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '事件名称描述',
  `flow_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '流程ID',
  `request_body` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '请求参数',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`record_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='e签宝回调记录';

CREATE TABLE `t_esign_request_record` (
  `record_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `url` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '请求URL',
  `http_method` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '请求类型',
  `params` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '参数',
  `headers` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '请求头',
  `response_body` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '返回值',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`record_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='e签宝请求记录';

CREATE TABLE `t_etc` (
  `etc_id` bigint unsigned NOT NULL COMMENT 'ID',
  `etc_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '油卡号',
  `enterprise_id` bigint unsigned DEFAULT NULL COMMENT '所属公司',
  `type` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '类型',
  `user_id` bigint unsigned DEFAULT NULL COMMENT '持卡人',
  `user_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '持卡人姓名',
  `use_vehicle_id` bigint unsigned DEFAULT NULL COMMENT '持卡车',
  `use_time` datetime DEFAULT NULL COMMENT '持卡时间',
  `password` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '密码',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人ID',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`etc_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='ETC表';

CREATE TABLE `t_etc_balance_record` (
  `balance_record_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `balance_record_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '编号',
  `etc_id` bigint unsigned NOT NULL COMMENT '油卡ID',
  `income_flag` tinyint NOT NULL DEFAULT '0' COMMENT '收入标识',
  `before_balance` decimal(10,2) NOT NULL COMMENT '变动前金额',
  `change_balance` decimal(10,2) NOT NULL COMMENT '变动金额',
  `after_balance` decimal(10,2) NOT NULL COMMENT '变动后金额',
  `recharge_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '充值时间',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除标识',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人ID',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`balance_record_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='ETC金额变动表';

CREATE TABLE `t_expire_reminder_time` (
  `id` bigint unsigned NOT NULL COMMENT '主键',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `config` varchar(2000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='到期提醒时间配置';

CREATE TABLE `t_expired_certificate` (
  `id` bigint unsigned NOT NULL,
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `module_type` smallint NOT NULL COMMENT '模块类型',
  `module_id` bigint unsigned NOT NULL COMMENT '模块id',
  `module_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '模块业务名称',
  `type` smallint NOT NULL COMMENT '证件类型',
  `status` smallint NOT NULL COMMENT '到期状态',
  `expired_time` date NOT NULL COMMENT '到期时间',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL DEFAULT '',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`) USING BTREE,
  UNIQUE KEY `uk_module_type` (`module_type`,`module_id`,`type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='到期证件';

CREATE TABLE `t_feedback` (
  `feedback_id` bigint unsigned NOT NULL COMMENT '主键',
  `feedback_content` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '反馈内容',
  `feedback_attachment` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '反馈图片',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人id',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '创建人姓名',
  `department_id` bigint unsigned NOT NULL COMMENT '部门id',
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`feedback_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='意见反馈';

CREATE TABLE `t_file` (
  `file_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `folder_type` tinyint unsigned NOT NULL COMMENT '文件夹类型 1、通用 2、货主相关',
  `file_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '文件名称',
  `file_size` int DEFAULT NULL COMMENT '文件大小',
  `file_key` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '文件key，用于文件下载',
  `file_type` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '文件类型',
  `creator_id` bigint unsigned DEFAULT NULL COMMENT '创建人，即上传人',
  `creator_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '创建人姓名',
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP COMMENT '上次更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`file_id`) USING BTREE,
  UNIQUE KEY `uk_file_key` (`file_key`) USING BTREE,
  KEY `module_id_module_type` (`folder_type`) USING BTREE,
  KEY `module_type` (`folder_type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='文件表';

CREATE TABLE `t_fleet` (
  `fleet_id` bigint unsigned NOT NULL,
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `shorthand_code` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '速记码',
  `fleet_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '车队名称',
  `captain_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '车队长名称',
  `captain_phone` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '车队长联系方式',
  `captain_id_card` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '车队长身份证号',
  `captain_id_card_front_pic` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '身份证 国徽面',
  `captain_id_card_back_pic` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '身份证 人像面',
  `province` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '省份',
  `province_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '省份名称',
  `city` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '市',
  `city_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '城市名称',
  `district` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县',
  `district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县名称',
  `manager_id` bigint unsigned DEFAULT NULL COMMENT '负责人ID',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `audit_status` tinyint NOT NULL DEFAULT '1' COMMENT '审核状态  1待审核  2审核通过  3审核驳回',
  `audit_remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '审核备注',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人ID',
  `update_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`fleet_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='车队表';

CREATE TABLE `t_fleet_bank` (
  `bank_id` bigint unsigned NOT NULL,
  `fleet_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `bank_type` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '银行类型',
  `bank_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '银行名称',
  `bank_branch_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '支行名称',
  `account_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '开户名',
  `bank_account` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '银行账号',
  `attachment` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `default_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '默认状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`bank_id`) USING BTREE,
  KEY `idx_fleet_id` (`fleet_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='车队银行账号';

CREATE TABLE `t_fleet_item` (
  `fleet_item_id` bigint unsigned NOT NULL COMMENT '唯一ID',
  `fleet_id` bigint unsigned NOT NULL COMMENT '车队ID',
  `item_id` bigint unsigned NOT NULL COMMENT '关联ID',
  `item_type` int NOT NULL COMMENT '1司机 2车辆',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`fleet_item_id`) USING BTREE,
  UNIQUE KEY `uk_fleet_item` (`fleet_id`,`item_id`,`item_type`) USING BTREE,
  KEY `idx_fleet_id` (`fleet_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='车队-司机车辆关联表';

CREATE TABLE `t_flow` (
  `flow_id` bigint unsigned NOT NULL,
  `flow_type` tinyint(1) NOT NULL COMMENT '流程类型',
  `flow_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '流程名称',
  `flow_config` varchar(2000) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '流程配置信息',
  `flow_desc` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '流程描述',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '创建时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`flow_id`) USING BTREE,
  UNIQUE KEY `uk_flow_type` (`flow_type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='流程表';

CREATE TABLE `t_flow_insance_comment` (
  `comment_id` bigint unsigned NOT NULL COMMENT '主键',
  `instance_id` bigint unsigned NOT NULL COMMENT '实例ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `instance_task_id` bigint unsigned NOT NULL COMMENT '实例任务ID',
  `creator` bigint unsigned NOT NULL COMMENT '评论人',
  `receiver` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '接收人',
  `content` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '评论内容',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`comment_id`) USING BTREE,
  KEY `idx_instance_id` (`instance_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='审批流评论';

CREATE TABLE `t_flow_instance` (
  `instance_id` bigint unsigned NOT NULL,
  `flow_id` bigint unsigned NOT NULL COMMENT '流程id',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `flow_type` tinyint NOT NULL COMMENT '流程类型',
  `audit_status` tinyint NOT NULL COMMENT '审批状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销',
  `initiator_id` bigint unsigned NOT NULL COMMENT '发起人id',
  `current_task_id` bigint unsigned NOT NULL COMMENT '当前任务id',
  `current_task_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '当前任务名称',
  `current_handlers` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '当前任务处理人id',
  `current_handler_names` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '当前任务处理人名称',
  `current_operate_code` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'NONE' COMMENT '当前任务的操作代码',
  `business_id` bigint unsigned DEFAULT NULL COMMENT '业务id',
  `business_code` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '业务编号',
  `business_data` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '业务数据',
  `extend_field1` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '业务扩展字段-用户id',
  `extend_field_name1` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `extend_field2` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '业务扩展字段-用户电话',
  `extend_field_name2` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `extend_field3` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '业务扩展字段-用户名称',
  `extend_field_name3` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `extend_field4` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '业务扩展字段',
  `extend_field_name4` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `extend_field5` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '业务扩展字段',
  `extend_field_name5` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `extend_field6` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '业务扩展字段',
  `extend_field_name6` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `extend_field7` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '业务扩展字段',
  `extend_field_name7` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `extend_field8` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '业务扩展字段',
  `extend_field_name8` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `extend_field9` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '业务扩展字段',
  `extend_field_name9` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `extend_field10` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '业务扩展字段',
  `extend_field_name10` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '申请备注',
  `finish_time` datetime DEFAULT NULL COMMENT '流程结束时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '创建时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`instance_id`) USING BTREE,
  KEY `idx_flow_id` (`flow_id`) USING BTREE,
  KEY `idx_current_task_id` (`current_task_id`) USING BTREE,
  KEY `idx_flow_type` (`flow_type`) USING BTREE,
  KEY `idx_audit_status` (`audit_status`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='流程实例表';

CREATE TABLE `t_flow_instance_task` (
  `instance_task_id` bigint unsigned NOT NULL,
  `instance_id` bigint unsigned NOT NULL COMMENT '流程实例d',
  `flow_id` bigint unsigned NOT NULL COMMENT '流程id',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `task_id` bigint unsigned NOT NULL COMMENT '任务id',
  `task_type` tinyint(1) NOT NULL COMMENT '任务类型：1开始，2审核，3网关，4抄送',
  `task_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '任务名称',
  `task_listener` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '任务监听',
  `operate_code` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'NONE' COMMENT '操作代码',
  `handlers` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '任务处理人id',
  `handler_names` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '任务处理人名称',
  `handle_flag` tinyint(1) NOT NULL COMMENT '是否此任务已处理',
  `audit_status` tinyint(1) NOT NULL COMMENT '审核状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销',
  `audit_remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '审核备注',
  `finish_time` datetime DEFAULT NULL COMMENT '审批时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '创建时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`instance_task_id`) USING BTREE,
  KEY `idx_instance_id` (`instance_id`) USING BTREE,
  KEY `idx_task_id` (`task_id`) USING BTREE,
  KEY `idx_audit_status` (`audit_status`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='流程实例任务表';

CREATE TABLE `t_flow_instance_task_record` (
  `record_id` bigint unsigned NOT NULL,
  `instance_id` bigint unsigned NOT NULL COMMENT '流程实例id',
  `flow_id` bigint unsigned NOT NULL COMMENT '流程id',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `task_id` bigint unsigned NOT NULL COMMENT '任务id',
  `handler` bigint unsigned NOT NULL COMMENT '处理人id',
  `audit_status` tinyint(1) NOT NULL COMMENT '审核状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销',
  `audit_remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '创建时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`record_id`) USING BTREE,
  KEY `idx_instance_id` (`instance_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='流程实例任务记录表';

CREATE TABLE `t_flow_task` (
  `task_id` bigint unsigned NOT NULL,
  `flow_id` bigint unsigned NOT NULL COMMENT '流程id',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `task_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '任务名称',
  `task_type` tinyint(1) NOT NULL COMMENT '任务类型：1开始，2审核，3网关，4抄送',
  `task_config` varchar(5000) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '任务配置信息',
  `task_listener` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '任务监听',
  `operate_code` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT 'NONE' COMMENT '操作代码，可根据此字段判断进行什么样的操作',
  `parent_ids` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '上级任务id',
  `task_desc` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '任务描述',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '创建时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`task_id`) USING BTREE,
  KEY `idx_flow_id` (`flow_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='流程任务表';

CREATE TABLE `t_flow_wait_handle` (
  `id` bigint unsigned NOT NULL COMMENT 'id',
  `employee_id` bigint unsigned NOT NULL COMMENT '员工Id',
  `flow_type` tinyint NOT NULL COMMENT '类型',
  `num` int NOT NULL COMMENT '待办数量',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`) USING BTREE,
  UNIQUE KEY `uk_employee_type` (`employee_id`,`flow_type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='待办';

CREATE TABLE `t_heart_beat_record` (
  `heart_beat_record_id` bigint unsigned NOT NULL COMMENT '唯一ID',
  `project_path` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '项目名称',
  `server_ip` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '服务器ip',
  `process_no` int NOT NULL COMMENT '进程号',
  `process_start_time` datetime NOT NULL COMMENT '进程开启时间',
  `heart_beat_time` datetime NOT NULL COMMENT '心跳时间',
  PRIMARY KEY (`heart_beat_record_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='公用服务-服务心跳';

CREATE TABLE `t_help_doc` (
  `help_doc_id` bigint unsigned NOT NULL,
  `help_doc_catalog_id` bigint unsigned NOT NULL COMMENT '类型1公告 2动态',
  `title` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '标题',
  `content_text` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '文本内容',
  `content_html` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT 'html内容',
  `attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `sort` int NOT NULL DEFAULT '0' COMMENT '排序',
  `page_view_count` int NOT NULL DEFAULT '0' COMMENT '页面浏览量，传说中的pv',
  `user_view_count` int NOT NULL DEFAULT '0' COMMENT '用户浏览量，传说中的uv',
  `author` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '作者',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`help_doc_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='帮助文档';

CREATE TABLE `t_help_doc_catalog` (
  `help_doc_catalog_id` bigint unsigned NOT NULL COMMENT '帮助文档目录',
  `name` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '名称',
  `sort` int NOT NULL DEFAULT '0' COMMENT '排序字段',
  `parent_id` bigint unsigned NOT NULL COMMENT '父级id',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`help_doc_catalog_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='帮助文档目录';

CREATE TABLE `t_help_doc_relation` (
  `relation_id` bigint unsigned NOT NULL COMMENT '关联id',
  `relation_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '关联名称',
  `help_doc_id` bigint unsigned NOT NULL COMMENT '文档id',
  `create_time` datetime DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`relation_id`,`help_doc_id`) USING BTREE,
  UNIQUE KEY `uni_menu_help_doc` (`relation_id`,`help_doc_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='帮助文档关联表';

CREATE TABLE `t_help_doc_view_record` (
  `help_doc_id` bigint unsigned NOT NULL COMMENT '帮助文档id',
  `user_id` bigint unsigned NOT NULL COMMENT '用户id',
  `user_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '用户名称',
  `page_view_count` int DEFAULT '0' COMMENT '查看次数',
  `first_ip` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '首次ip',
  `first_user_agent` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '首次用户设备等标识',
  `last_ip` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '最后一次ip',
  `last_user_agent` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '最后一次用户设备等标识',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`help_doc_id`,`user_id`) USING BTREE,
  UNIQUE KEY `uk_notice_employee` (`help_doc_id`,`user_id`) USING BTREE COMMENT '资讯员工'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='帮助文档浏览记录';

CREATE TABLE `t_insurance` (
  `insurance_id` bigint unsigned NOT NULL COMMENT '保险ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属企业id',
  `policy_number` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '保单号',
  `insurance_company_code` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '保险公司代码',
  `insurance_type` int NOT NULL COMMENT '保险类型',
  `module_id` bigint unsigned NOT NULL COMMENT '保险对象ID',
  `module_type` int NOT NULL COMMENT '保险对象类型 1车辆 2托架',
  `insurance_amount` decimal(11,2) NOT NULL COMMENT '保险金额',
  `policy_insurance_amount` decimal(11,2) NOT NULL COMMENT '保险单费用',
  `effect_date` date DEFAULT NULL COMMENT '投保时间',
  `expire_date` date NOT NULL COMMENT '有效期至',
  `attachment` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `enroll_date` date DEFAULT NULL COMMENT '登记日期',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL,
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人ID',
  `update_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`insurance_id`) USING BTREE,
  KEY `idx_insurance_type` (`insurance_type`) USING BTREE,
  KEY `idx_module_id` (`module_id`) USING BTREE,
  KEY `idx_module_type` (`module_type`) USING BTREE,
  KEY `idx_enterprise` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='保险表';

CREATE TABLE `t_location` (
  `location_id` bigint unsigned NOT NULL COMMENT '位置ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `location_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '位置名称',
  `type` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '位置类型',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`location_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='存放位置';

CREATE TABLE `t_login_log` (
  `login_log_id` bigint unsigned NOT NULL COMMENT '主键',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `user_id` bigint unsigned NOT NULL COMMENT '用户id',
  `user_type` int NOT NULL COMMENT '用户类型',
  `user_name` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '用户名',
  `login_ip` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '用户ip',
  `login_ip_region` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '用户ip地区',
  `user_agent` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci COMMENT 'user-agent信息',
  `login_result` int NOT NULL COMMENT '登录结果：0成功 1失败 2 退出',
  `unique_code` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '登录唯一码',
  `login_exception_flag` tinyint NOT NULL COMMENT '登录异常标识',
  `remark` varchar(2000) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '备注',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`login_log_id`) USING BTREE,
  KEY `customer_id` (`user_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='用户登录日志';

CREATE TABLE `t_maintenance` (
  `maintenance_id` bigint unsigned NOT NULL COMMENT '车辆保养表ID',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `enterprise_id` bigint unsigned DEFAULT NULL COMMENT '企业ID',
  `maintenance_person` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '保养人',
  `maintenance_plant` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '保养地点',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `mileage` decimal(20,2) NOT NULL COMMENT '保养里程',
  `maintenance_date` datetime NOT NULL COMMENT '保养时间',
  `next_maintenance_date` datetime DEFAULT NULL COMMENT '下次保养时间',
  `next_maintenance_mileage` decimal(20,2) DEFAULT NULL COMMENT '下次保养里程',
  `deleted_flag` tinyint NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人ID',
  `update_user_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '更新人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`maintenance_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='车辆保养表';

CREATE TABLE `t_maintenance_content` (
  `maintenance_content_id` bigint unsigned NOT NULL COMMENT '保养内容ID',
  `maintenance_id` bigint unsigned NOT NULL COMMENT '保养表ID',
  `maintenance_content` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '保养内容',
  `maintenance_amount` decimal(20,4) NOT NULL COMMENT '保养费用',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`maintenance_content_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='车辆保养内容表';

CREATE TABLE `t_material_business_type` (
  `business_type_id` bigint unsigned NOT NULL COMMENT '业务类型ID',
  `business_type_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '业务类型名称',
  `business_type_code` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '业务代码',
  `enterprise_id` bigint unsigned DEFAULT NULL COMMENT '企业id',
  `trip_type` tinyint NOT NULL COMMENT '运输类型（1去程 2回程 3短驳）',
  `default_flag` tinyint(1) NOT NULL COMMENT '默认状态',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名称',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`business_type_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='业务资料-业务类型';

CREATE TABLE `t_material_cabinet` (
  `cabinet_id` bigint unsigned NOT NULL COMMENT '柜型ID',
  `cabinet_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '柜型名称',
  `enterprise_id` bigint unsigned DEFAULT NULL COMMENT '企业id',
  `tare` decimal(10,2) NOT NULL COMMENT '柜型皮重',
  `default_flag` tinyint(1) NOT NULL COMMENT '默认状态',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`cabinet_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='业务资料-柜型管理';

CREATE TABLE `t_material_company` (
  `company_id` bigint unsigned NOT NULL COMMENT '公司ID',
  `company_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '公司名称',
  `company_code` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '公司编号',
  `contact` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系人',
  `contact_phone` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系人电话',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人名称',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`company_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='业务资料-公司管理';

CREATE TABLE `t_material_customs_broker` (
  `customs_broker_id` bigint unsigned NOT NULL COMMENT '报关行ID',
  `customs_broker_short_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '报关行简称',
  `customs_broker_code` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '报关行编号',
  `customs_broker_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '报关行名称',
  `province` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '省份',
  `province_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '省份名称',
  `city` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '市',
  `city_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '城市名称',
  `district` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县',
  `district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县名称',
  `address` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '详细地址',
  `contact` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系人',
  `contact_phone` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系人电话',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`customs_broker_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='业务资料-报关行';

CREATE TABLE `t_material_goods` (
  `goods_id` bigint unsigned NOT NULL COMMENT '货物ID',
  `enterprise_id` bigint unsigned DEFAULT NULL COMMENT '企业id',
  `goods_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '货物名称',
  `goods_type` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '货物类型',
  `sort` int NOT NULL DEFAULT '0' COMMENT '排序',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`goods_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='业务资料-货物管理';

CREATE TABLE `t_material_yard` (
  `yard_id` bigint unsigned NOT NULL COMMENT '堆场ID',
  `enterprise_id` bigint unsigned DEFAULT NULL COMMENT '企业id',
  `yard_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '堆场名称',
  `yard_code` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '堆场编号',
  `province` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '省份',
  `province_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '省份名称',
  `city` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '市',
  `city_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '城市名称',
  `district` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '区县',
  `district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '区县名称',
  `address` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '详细地址',
  `contact` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '联系人',
  `contact_phone` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '联系人电话',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`yard_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='业务资料-堆场管理';

CREATE TABLE `t_menu` (
  `menu_id` bigint unsigned NOT NULL COMMENT '菜单ID',
  `menu_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '菜单名称',
  `menu_type` int NOT NULL COMMENT '类型 1、目录 2、菜单 3、功能点',
  `platform_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否为平台端菜单',
  `parent_id` bigint unsigned NOT NULL COMMENT '父菜单ID',
  `sort` int DEFAULT NULL COMMENT '显示顺序',
  `path` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '路由地址',
  `component` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '组件路径',
  `perms` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '权限字符串',
  `perms_identifier` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '权限字符串',
  `icon` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '菜单图标',
  `context_menu_id` bigint unsigned DEFAULT NULL COMMENT '功能点关联菜单ID',
  `frame_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '是否为外链',
  `cache_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '是否缓存',
  `visible_flag` tinyint(1) NOT NULL DEFAULT '1' COMMENT '显示状态',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`menu_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='菜单表';

CREATE TABLE `t_mobile_app` (
  `id` bigint unsigned NOT NULL COMMENT '记录ID',
  `platform_type` tinyint unsigned NOT NULL COMMENT '平台类型（1安卓  2苹果）',
  `version_no` varchar(20) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '版本号',
  `force_update_flag` tinyint unsigned NOT NULL COMMENT '是否强制更新',
  `update_desc` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '版本更新内容描述',
  `app_file` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT 'app文件key',
  `newest_flag` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '是否是否最新版',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`id`) USING BTREE,
  KEY `idx_version_no` (`version_no`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='移动端App版本管理';

CREATE TABLE `t_msg` (
  `msg_id` bigint unsigned NOT NULL COMMENT '消息id',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `msg_type` smallint NOT NULL COMMENT '消息类型 100审批 200货主 300司机 400挂车 500车辆 600订单 700合同 800应收账款',
  `msg_sub_type` smallint NOT NULL COMMENT '消息子类型 消息主类型x10之后顺延，例如：审批开始是 1000 货主2000 司机 3000 等',
  `receiver_type` tinyint NOT NULL COMMENT '接收者类型 1后管 2货主 3司机',
  `receiver_id` bigint unsigned NOT NULL COMMENT '接收者id',
  `data_id` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL DEFAULT '' COMMENT '相关数据id',
  `title` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '标题',
  `content` varchar(3000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '内容',
  `read_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '是否已读',
  `read_time` datetime DEFAULT NULL COMMENT '已读时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`msg_id`) USING BTREE,
  KEY `idx_msg` (`msg_type`,`msg_sub_type`,`receiver_type`,`receiver_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='通知消息';

CREATE TABLE `t_news` (
  `news_id` bigint unsigned NOT NULL,
  `news_type` tinyint NOT NULL COMMENT '资讯类型1公告 2动态',
  `title` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '标题',
  `category_id` bigint unsigned NOT NULL COMMENT '分类',
  `all_visible_flag` tinyint(1) NOT NULL COMMENT '是否全部可见',
  `scheduled_publish_flag` tinyint(1) NOT NULL COMMENT '是否定时发布',
  `publish_time` datetime NOT NULL COMMENT '发布时间',
  `publish_flag` tinyint(1) NOT NULL COMMENT '是否发布',
  `content_text` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '文本内容',
  `content_html` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT 'html内容',
  `attachment_file` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `views_num` int NOT NULL DEFAULT '0' COMMENT '浏览量',
  `seq` int NOT NULL DEFAULT '0' COMMENT '排序',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `update_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL,
  `create_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL,
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`news_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA-资讯';

CREATE TABLE `t_news_view_record` (
  `id` bigint unsigned NOT NULL,
  `news_id` bigint unsigned NOT NULL COMMENT '资讯id',
  `employee_id` bigint unsigned NOT NULL COMMENT '员工id',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`) USING BTREE,
  UNIQUE KEY `uk_news_employee` (`news_id`,`employee_id`) USING BTREE COMMENT '资讯员工'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA-资讯浏览记录';

CREATE TABLE `t_news_visible_range` (
  `id` bigint unsigned NOT NULL,
  `news_id` bigint unsigned NOT NULL COMMENT '资讯id',
  `data_type` tinyint NOT NULL COMMENT '数据类型1员工 2部门',
  `data_id` bigint unsigned NOT NULL COMMENT '员工or部门id',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`) USING BTREE,
  UNIQUE KEY `uk_news_data` (`news_id`,`data_type`,`data_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA-资讯可见范围';

CREATE TABLE `t_notice` (
  `notice_id` bigint unsigned NOT NULL,
  `notice_type_id` bigint unsigned NOT NULL COMMENT '类型1公告 2动态',
  `notice_push_type` int NOT NULL DEFAULT '1' COMMENT '推送类型 1平台推送 2司机推送',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `title` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '标题',
  `all_visible_flag` tinyint(1) NOT NULL COMMENT '是否全部可见',
  `scheduled_publish_flag` tinyint(1) NOT NULL COMMENT '是否定时发布',
  `publish_time` datetime NOT NULL COMMENT '发布时间',
  `content_text` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '文本内容',
  `content_html` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT 'html内容',
  `attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `page_view_count` int NOT NULL DEFAULT '0' COMMENT '页面浏览量，传说中的pv',
  `user_view_count` int NOT NULL DEFAULT '0' COMMENT '用户浏览量，传说中的uv',
  `source` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '来源',
  `author` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '作者',
  `document_number` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '文号，如：1024创新实验室发〔2022〕字第36号',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0',
  `create_user_id` bigint unsigned DEFAULT NULL COMMENT '创建人',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`notice_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA-通知公告';

CREATE TABLE `t_notice_type` (
  `notice_type_id` bigint unsigned NOT NULL COMMENT '通知类型',
  `notice_type_name` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '类型名称',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`notice_type_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='通知类型';

CREATE TABLE `t_notice_view_record` (
  `notice_id` bigint unsigned NOT NULL COMMENT '通知公告id',
  `employee_id` bigint unsigned NOT NULL COMMENT '员工id',
  `page_view_count` int DEFAULT '0' COMMENT '查看次数',
  `first_ip` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '首次ip',
  `first_user_agent` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '首次用户设备等标识',
  `last_ip` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '最后一次ip',
  `last_user_agent` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '最后一次用户设备等标识',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`notice_id`,`employee_id`) USING BTREE,
  UNIQUE KEY `uk_notice_employee` (`notice_id`,`employee_id`) USING BTREE COMMENT '资讯员工'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA-通知公告浏览记录';

CREATE TABLE `t_notice_visible_range` (
  `notice_id` bigint unsigned NOT NULL COMMENT '资讯id',
  `data_type` tinyint NOT NULL COMMENT '数据类型1员工 2部门',
  `data_id` bigint unsigned NOT NULL COMMENT '员工or部门id',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  UNIQUE KEY `uk_notice_data` (`notice_id`,`data_type`,`data_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA-通知公告可见范围';

CREATE TABLE `t_oa_bank` (
  `bank_id` bigint unsigned NOT NULL COMMENT '银行信息ID',
  `bank_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '开户银行',
  `account_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '账户名称',
  `account_number` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '账号',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `business_flag` tinyint(1) NOT NULL COMMENT '是否对公',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业ID',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`bank_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA-银行信息';

CREATE TABLE `t_oa_cost_apply` (
  `apply_id` bigint unsigned NOT NULL COMMENT '费用ID',
  `apply_no` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '费用编号',
  `apply_date` datetime NOT NULL COMMENT '申请日期',
  `status` int NOT NULL COMMENT '状态',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所在企业',
  `department_id` bigint unsigned NOT NULL COMMENT '所在部门',
  `apply_user_id` bigint unsigned NOT NULL COMMENT '申请人',
  `total_amount` decimal(15,4) NOT NULL DEFAULT '0.0000' COMMENT '申请金额',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`apply_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA-费用申请表';

CREATE TABLE `t_oa_cost_apply_item` (
  `apply_item_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `apply_id` bigint unsigned NOT NULL COMMENT '主表ID',
  `apply_item_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '报销项目',
  `apply_amount` decimal(15,4) NOT NULL COMMENT '报销金额',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`apply_item_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA-费用申请明细表';

CREATE TABLE `t_oa_enterprise` (
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业ID',
  `enterprise_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '企业名称',
  `enterprise_logo` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '企业logo',
  `domain_name` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '域名列表，逗号分割',
  `platform_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否平台端账号',
  `type` int NOT NULL DEFAULT '1' COMMENT '类型 1非网络货运平台企业 2网络货运平台企业',
  `access_key` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL,
  `unified_social_credit_code` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '统一社会信用代码',
  `network_freight_transport_code` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '道路运输经营许可证',
  `contact` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '联系人',
  `contact_phone` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '联系人电话',
  `email` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '邮箱',
  `province` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '省份',
  `province_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '省份名称',
  `city` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '市',
  `city_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '城市名称',
  `district` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县',
  `district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县名称',
  `address` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '详细地址',
  `business_license` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '营业执照',
  `enterprise_short_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '企业简称',
  `website_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '站点名称',
  `website_desc` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '站点描述',
  `bei_an_no` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '站点备案号',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA-企业';

CREATE TABLE `t_oa_enterprise_business_setting` (
  `business_setting_id` bigint unsigned NOT NULL COMMENT '主键',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '公司ID',
  `setting_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '业务设置名称',
  `setting_key` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '业务设置key',
  `setting_value` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '业务设置内容',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '上次修改时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`business_setting_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='OA企业-业务设置';

CREATE TABLE `t_oa_enterprise_employee` (
  `enterprise_employee_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `enterprise_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '订单ID',
  `employee_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '员工ID',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`enterprise_employee_id`) USING BTREE,
  UNIQUE KEY `uk_enterprise_employee` (`enterprise_id`,`employee_id`) USING BTREE,
  KEY `idx_employee_id` (`employee_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA企业-员工关联表';

CREATE TABLE `t_oa_enterprise_esign_config` (
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业ID',
  `app_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '应用ID',
  `app_secret` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '应用secret',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  UNIQUE KEY `uk_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA企业e签宝配置模块';

CREATE TABLE `t_oa_invoice` (
  `invoice_id` bigint unsigned NOT NULL COMMENT '发票信息ID',
  `invoice_heads` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '开票抬头',
  `taxpayer_identification_number` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '纳税人识别号',
  `account_number` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '银行账户',
  `bank_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '开户行',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业ID',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`invoice_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='OA-发票信息';

CREATE TABLE `t_oil_card` (
  `oil_card_id` bigint unsigned NOT NULL COMMENT 'ID',
  `master_oil_card_id` bigint unsigned NOT NULL DEFAULT '0' COMMENT '主卡ID',
  `oil_card_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '油卡号',
  `enterprise_id` bigint unsigned DEFAULT NULL COMMENT '所属公司',
  `type` tinyint NOT NULL COMMENT '类型',
  `fuel_type` tinyint NOT NULL COMMENT '燃料类型',
  `brand` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '品牌',
  `purpose` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '用途',
  `receive_user_id` bigint unsigned DEFAULT NULL COMMENT '领卡人',
  `use_driver_id` bigint unsigned DEFAULT NULL COMMENT '持卡人',
  `use_vehicle_id` bigint unsigned DEFAULT NULL COMMENT '持卡车',
  `use_time` datetime DEFAULT NULL COMMENT '持卡时间',
  `begin_balance` decimal(9,2) NOT NULL DEFAULT '0.00' COMMENT '期初余额',
  `balance` decimal(9,2) NOT NULL DEFAULT '0.00' COMMENT '余额',
  `pre_distribution_balance` decimal(9,2) NOT NULL DEFAULT '0.00' COMMENT '待分配金额',
  `pre_recharge_amount` decimal(9,2) NOT NULL DEFAULT '0.00' COMMENT '计划充值金额',
  `password` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '密码',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `fixed_point_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '是否定点加油',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`oil_card_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_type` (`type`) USING BTREE,
  KEY `idx_master_oil_card_id` (`master_oil_card_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='油卡表';

CREATE TABLE `t_oil_card_balance_record` (
  `balance_record_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `balance_record_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '编号',
  `oil_card_id` bigint unsigned NOT NULL COMMENT '油卡ID',
  `oil_card_type` int NOT NULL COMMENT '油卡类型',
  `record_type` int NOT NULL DEFAULT '1' COMMENT '交易记录类型',
  `record_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '交易记录类型',
  `before_balance` decimal(10,2) NOT NULL COMMENT '主卡变动前金额',
  `change_balance` decimal(10,2) NOT NULL COMMENT '主卡变动金额',
  `after_balance` decimal(10,2) NOT NULL COMMENT '主卡变动后金额',
  `related_record_id` bigint unsigned DEFAULT NULL COMMENT '影响的油卡ID',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `transaction_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '交易时间',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`balance_record_id`) USING BTREE,
  KEY `idx_oil_card_id` (`oil_card_id`) USING BTREE,
  KEY `idx_oil_card_type` (`oil_card_type`) USING BTREE,
  KEY `idx_type` (`record_type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='油卡金额变动表';

CREATE TABLE `t_oil_card_enterprise` (
  `id` bigint unsigned NOT NULL COMMENT '主键ID',
  `oil_card_id` bigint unsigned NOT NULL COMMENT '油卡ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`id`) USING BTREE,
  UNIQUE KEY `uk_shipper_enterprise` (`oil_card_id`,`enterprise_id`) USING BTREE,
  KEY `idx_oil_card_id` (`oil_card_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='油卡与公司关联表';

CREATE TABLE `t_operate_log` (
  `operate_log_id` bigint unsigned NOT NULL COMMENT '主键',
  `operate_user_id` bigint unsigned NOT NULL COMMENT '用户id',
  `operate_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '用户名称',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `module` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '操作模块',
  `content` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '操作内容',
  `url` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '请求路径',
  `method` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '请求方法',
  `param` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci COMMENT '请求参数',
  `success_flag` tinyint DEFAULT NULL COMMENT '请求结果 0失败 1成功',
  `fail_reason` longtext CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci COMMENT '失败原因',
  `ip` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT 'ip地址',
  `user_agent` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT 'userAgent',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`operate_log_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='操作日志';

CREATE TABLE `t_order` (
  `order_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `order_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '订单编号',
  `shipper_id` bigint unsigned NOT NULL COMMENT '货主ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业ID',
  `nft_enterprise_id` bigint unsigned DEFAULT NULL COMMENT '网络货运平台高公司',
  `order_type` int NOT NULL DEFAULT '0' COMMENT '订单类型',
  `split_transport_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否分段运输',
  `schedule_id` bigint unsigned NOT NULL COMMENT '调度员',
  `area_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '所属区域',
  `business_type_code` int NOT NULL COMMENT '运输类型',
  `container_business_type_id` bigint unsigned DEFAULT NULL COMMENT '业务类型',
  `cabinet_id` bigint unsigned DEFAULT NULL COMMENT '柜型',
  `distance` bigint DEFAULT NULL COMMENT '距离',
  `status` int NOT NULL COMMENT '状态',
  `container_location` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '提箱地点',
  `placing_location` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '装货地点',
  `unloading_location` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '卸货地点',
  `return_container_location` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '还箱地点',
  `transport_route_id` bigint unsigned DEFAULT NULL COMMENT '运输路线ID',
  `single_trip_receive_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '单趟应收金额',
  `single_trip_freight_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '单趟应付金额',
  `schedule_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '分配状态',
  `tax_point` int NOT NULL DEFAULT '0' COMMENT '税点',
  `load_time` datetime DEFAULT NULL COMMENT '装货时间',
  `unload_time` datetime DEFAULT NULL COMMENT '卸货时间',
  `latest_packing_time` datetime DEFAULT NULL COMMENT '最迟装货时间',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `shipper_contact` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '客户联系人',
  `shipper_order_number` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '客户订单号',
  `manager_id` bigint unsigned DEFAULT NULL COMMENT '业务负责人',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人名称',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人ID',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`order_id`) USING BTREE,
  KEY `idx_shipper_id` (`shipper_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_schedule_id` (`schedule_id`) USING BTREE,
  KEY `idx_business_type_code` (`business_type_code`) USING BTREE,
  KEY `idx_container_business_type_id` (`container_business_type_id`) USING BTREE,
  KEY `idx_cabinet_id` (`cabinet_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='订单表';

CREATE TABLE `t_order_cost` (
  `order_cost_id` bigint unsigned NOT NULL COMMENT '订单费用ID',
  `order_id` bigint unsigned NOT NULL COMMENT '订单ID',
  `cost_item_id` bigint unsigned NOT NULL COMMENT '费用项ID',
  `cost_item_type` int NOT NULL COMMENT '费用项类型',
  `category` int NOT NULL COMMENT '分类',
  `cost_item_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '费用项名称',
  `cost_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '费用',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`order_cost_id`) USING BTREE,
  KEY `idx_order_id` (`order_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='订单-费用表';

CREATE TABLE `t_order_goods` (
  `order_goods_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `order_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '订单ID',
  `goods_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '货物名称',
  `goods_type` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '货物类型分类',
  `goods_quantity` decimal(11,3) NOT NULL DEFAULT '0.000' COMMENT '货物量',
  `goods_unit` tinyint NOT NULL DEFAULT '0' COMMENT '获取单位',
  `remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`order_goods_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='订单的货物信息';

CREATE TABLE `t_order_item` (
  `order_item_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `order_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '订单ID',
  `description_of_goods` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '货物名称',
  `cargo_type_classification_code` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '货物类型分类',
  `goods_item_gross_weight` decimal(11,3) DEFAULT '0.000' COMMENT '毛重',
  `count` int DEFAULT '0' COMMENT '数量',
  `cube` decimal(11,3) DEFAULT '0.000' COMMENT '体积',
  `remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`order_item_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='订单的货物信息';

CREATE TABLE `t_order_mail_address` (
  `id` bigint unsigned NOT NULL COMMENT '唯一ID',
  `order_id` bigint unsigned NOT NULL COMMENT '订单ID',
  `consignee` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '收货人姓名',
  `telephone` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '收货人联系电话',
  `customer_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '收货单位',
  `identification_number_of_the_taxpayer` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '收货认识别号',
  `create_time` datetime DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`) USING BTREE,
  KEY `idx_receive_order_id` (`order_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='订单的收货人信息';

CREATE TABLE `t_order_path` (
  `order_path_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `order_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '订单ID',
  `type` int NOT NULL COMMENT '运输路线类型',
  `province` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '省份',
  `province_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '省份名称',
  `city` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '市',
  `city_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '城市名称',
  `district` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县',
  `district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县名称',
  `address` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '详细地址',
  `contact_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系人',
  `contact_phone` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系电话',
  `longitude` decimal(20,6) DEFAULT NULL COMMENT '纬度',
  `latitude` decimal(20,6) DEFAULT NULL COMMENT '经度',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`order_path_id`) USING BTREE,
  KEY `idx_order_id` (`order_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='订单的地点信息表';

CREATE TABLE `t_pay_order` (
  `pay_order_id` bigint unsigned NOT NULL COMMENT '付款单id',
  `pay_order_number` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '付款单号',
  `order_id` bigint unsigned NOT NULL DEFAULT '0' COMMENT '订单id',
  `order_type` tinyint NOT NULL DEFAULT '0' COMMENT '单据类型 1普通 2网络 3安联',
  `nft_enterprise_id` bigint unsigned DEFAULT NULL COMMENT '网货企业id',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单id',
  `pay_order_type` tinyint NOT NULL COMMENT '付款单类型',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `shipper_id` bigint unsigned NOT NULL COMMENT '货主id',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机id',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆id',
  `fleet_id` bigint unsigned DEFAULT NULL COMMENT '车队id',
  `oil_card_id` bigint unsigned DEFAULT NULL COMMENT '油卡id',
  `payable_total_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '应付总金额',
  `paid_total_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '已支付总金额',
  `attachment` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '凭证附件',
  `sequence_code` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '交易流水号',
  `pay_time` datetime DEFAULT NULL COMMENT '付款时间',
  `audit_status` tinyint NOT NULL DEFAULT '1' COMMENT '审核状态',
  `pay_order_status` tinyint NOT NULL DEFAULT '10' COMMENT '付款单状态',
  `verification_flag` tinyint NOT NULL COMMENT '是否核销',
  `remark` varchar(2000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `flow_instance_id` bigint unsigned DEFAULT '0' COMMENT '审批流id',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`pay_order_id`) USING BTREE,
  KEY `idx_verification_flag` (`verification_flag`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_driver_id` (`driver_id`) USING BTREE,
  KEY `idx_vehicle_id` (`vehicle_id`) USING BTREE,
  KEY `idx_status` (`pay_order_status`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='付款单';

CREATE TABLE `t_pay_order_cost` (
  `pay_order_cost_id` bigint unsigned NOT NULL,
  `pay_order_id` bigint unsigned NOT NULL COMMENT '付款单id',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单id',
  `waybill_cost_id` bigint unsigned NOT NULL COMMENT '运单费用项',
  `cost_item_id` bigint unsigned NOT NULL COMMENT '费用项id',
  `cost_item_type` tinyint NOT NULL COMMENT '费用项类型',
  `cost_item_category` tinyint NOT NULL COMMENT '费用项分类',
  `cost_item_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '费用项名称',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `cost_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '应付金额',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`pay_order_cost_id`) USING BTREE,
  KEY `idx_pay_order_id` (`pay_order_id`) USING BTREE,
  KEY `idx_waybill_id` (`waybill_id`) USING BTREE,
  KEY `idx_waybill_cost_id` (`waybill_cost_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='付款单-费用项';

CREATE TABLE `t_pay_order_payment` (
  `pay_order_payment_id` bigint unsigned NOT NULL COMMENT '付款单-付款id',
  `pay_order_id` bigint unsigned NOT NULL COMMENT '付款单id',
  `pay_bank_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '付款银行',
  `pay_account_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '付款账户名',
  `pay_bank_account` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '付款银行账号',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人id',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名称',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`pay_order_payment_id`) USING BTREE,
  UNIQUE KEY `uk_pay_order_id` (`pay_order_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='付款单-付款信息';

CREATE TABLE `t_pay_order_receive` (
  `pay_order_receive_id` bigint unsigned NOT NULL COMMENT '付款单-收款id',
  `pay_order_id` bigint unsigned NOT NULL COMMENT '付款单id',
  `receive_bank_type` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '收款银行类型',
  `receive_bank_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '收款银行',
  `receive_bank_branch_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '收款支行',
  `receive_account_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '收款账户名',
  `receive_bank_account` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '收款银行账号',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`pay_order_receive_id`) USING BTREE,
  UNIQUE KEY `uk_pay_order_id` (`pay_order_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='付款单-收款信息';

CREATE TABLE `t_pay_order_vehicle_cost` (
  `pay_order_vehicle_cost_id` bigint unsigned NOT NULL,
  `pay_order_id` bigint unsigned NOT NULL COMMENT '付款单id',
  `vehicle_cost_id` bigint unsigned NOT NULL COMMENT '车辆费用id',
  `cost_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '费用金额',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`pay_order_vehicle_cost_id`) USING BTREE,
  KEY `idx_pay_order_id` (`pay_order_id`) USING BTREE,
  KEY `idx_vehicle_cost_id` (`vehicle_cost_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='付款单-车辆费用明细表';

CREATE TABLE `t_pay_order_verification` (
  `pay_order_verification_id` bigint unsigned NOT NULL COMMENT '付款单-核销id',
  `pay_order_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '付款id',
  `verification_attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '核销附件',
  `verification_remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '核销备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名称',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`pay_order_verification_id`) USING BTREE,
  UNIQUE KEY `uk_pay_order_id` (`pay_order_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='付款单-核销记录';

CREATE TABLE `t_pic` (
  `pic_id` bigint unsigned NOT NULL COMMENT '主键id',
  `type` int NOT NULL COMMENT '投放类型',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `title` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '图片标题',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '备注',
  `img_key` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '图片链接key',
  `enable_flag` tinyint unsigned NOT NULL DEFAULT '1' COMMENT '是否启用',
  `seq` int unsigned NOT NULL DEFAULT '0' COMMENT '排序',
  `start_time` datetime NOT NULL COMMENT '开始有效时间',
  `end_time` datetime NOT NULL COMMENT '结束有效时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '修改时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '添加时间',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_user_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '创建人',
  PRIMARY KEY (`pic_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='图片管理';

CREATE TABLE `t_receive_order` (
  `receive_order_id` bigint unsigned NOT NULL COMMENT '收款单ID',
  `receive_order_number` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '收款单号',
  `shipper_id` bigint unsigned NOT NULL COMMENT '货主ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '订单所属公司',
  `make_invoice_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '是否需要开票',
  `total_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '总金额',
  `tax_point` decimal(5,2) DEFAULT NULL COMMENT '税点',
  `remark` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '备注',
  `account_period_date` datetime DEFAULT NULL COMMENT '账期',
  `check_status` int NOT NULL DEFAULT '1' COMMENT '对账状态，默认1',
  `check_user_id` bigint unsigned DEFAULT NULL COMMENT '对账人',
  `check_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '对账人名称',
  `check_attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '对账凭证',
  `check_remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '对账备注',
  `check_time` datetime DEFAULT NULL COMMENT '对账时间',
  `invoice_status` int NOT NULL DEFAULT '1' COMMENT '开票状态，默认1',
  `verification_flag` tinyint NOT NULL DEFAULT '0' COMMENT '核销状态：默认0',
  `bill_attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '上传对账单附件',
  `attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `business_date` datetime DEFAULT NULL COMMENT '业务日期，账单月份',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned DEFAULT NULL COMMENT '创建人',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '创建人',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人',
  `update_version` bigint NOT NULL DEFAULT '0' COMMENT '版本号',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `delete_remark` varchar(1000) DEFAULT NULL COMMENT '作废原因',
  PRIMARY KEY (`receive_order_id`) USING BTREE,
  KEY `idx_shipper_id` (`shipper_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_check_status` (`check_status`) USING BTREE,
  KEY `idx_invoice_status` (`invoice_status`) USING BTREE,
  KEY `idx_verification_flag` (`verification_flag`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='收款单';

CREATE TABLE `t_receive_order_invoice` (
  `receive_order_invoice_id` bigint unsigned NOT NULL COMMENT '唯一ID',
  `receive_order_id` bigint unsigned NOT NULL COMMENT '收款单ID',
  `invoice_type` int NOT NULL COMMENT '发票类型',
  `invoice_kind_type` int NOT NULL COMMENT '发票种类',
  `invoice_amount` decimal(20,4) NOT NULL COMMENT '开票金额',
  `invoice_no` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '纳税人识别号',
  `invoice_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开票抬头',
  `invoice_phone` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开票电话',
  `invoice_bank_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开票银行',
  `invoice_bank_no` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开户行号',
  `invoice_address` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开票地址',
  `courier_number` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '快递单号',
  `invoice_status` int DEFAULT '1' COMMENT '开票状态，默认1',
  `invoice_user_id` bigint unsigned DEFAULT NULL COMMENT '开票人员',
  `invoice_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '开票人姓名',
  `invoice_number` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '发票号',
  `invoice_remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '开票备注',
  `invoice_attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '附件',
  `invoice_time` datetime DEFAULT NULL COMMENT '开票时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`receive_order_invoice_id`) USING BTREE,
  KEY `idx_receive_order_id` (`receive_order_id`) USING BTREE,
  KEY `idx_invoice_type` (`invoice_type`) USING BTREE,
  KEY `idx_invoice_kind_type` (`invoice_kind_type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='收款单-开票信息';

CREATE TABLE `t_receive_order_mail_address` (
  `id` bigint unsigned NOT NULL COMMENT '唯一ID',
  `receive_order_id` bigint unsigned NOT NULL COMMENT '收款单ID',
  `receive_person` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '收件人',
  `receive_person_phone` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '收件人电话',
  `receive_province_code` int unsigned DEFAULT NULL COMMENT '省份',
  `receive_province_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '省份名称',
  `receive_city_code` int unsigned DEFAULT NULL COMMENT '市',
  `receive_city_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '城市名',
  `receive_district_code` int unsigned DEFAULT NULL COMMENT '区县',
  `receive_district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '区县名',
  `receive_address` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '详细地址',
  `email` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '邮箱',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`) USING BTREE,
  KEY `idx_receive_order_id` (`receive_order_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='收款单-邮寄信息';

CREATE TABLE `t_receive_order_verification` (
  `record_id` bigint unsigned NOT NULL,
  `receive_order_id` bigint unsigned NOT NULL,
  `enterprise_id` bigint unsigned NOT NULL COMMENT '收款公司',
  `bank_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '开户银行',
  `account_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '账户名称',
  `account_number` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '账号',
  `verification_time` datetime DEFAULT NULL COMMENT '付款时间',
  `verification_amount` decimal(20,4) DEFAULT NULL COMMENT '付款金额',
  `attachment` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '凭证',
  `sequence_code` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '流水单号',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL DEFAULT '0' COMMENT '备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名称',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`record_id`) USING BTREE,
  KEY `idx_receive_order_id` (`receive_order_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='收款单-核销记录';

CREATE TABLE `t_receive_order_waybill` (
  `receive_waybill_id` bigint unsigned NOT NULL COMMENT '唯一ID',
  `receive_order_id` bigint unsigned NOT NULL COMMENT '应收帐款ID',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单ID',
  `receive_amount` decimal(20,4) NOT NULL COMMENT '费用',
  `remark` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '备注',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`receive_waybill_id`) USING BTREE,
  KEY `idx_receive_order_id` (`receive_order_id`) USING BTREE,
  KEY `idx_order_id` (`waybill_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='收款单-运单费用明细';

CREATE TABLE `t_reload_item` (
  `tag` varchar(255) CHARACTER SET utf8 COLLATE utf8_general_ci NOT NULL COMMENT '项名称',
  `args` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '参数 可选',
  `identification` varchar(255) CHARACTER SET utf8 COLLATE utf8_general_ci NOT NULL COMMENT '运行标识',
  `update_time` datetime DEFAULT NULL ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`tag`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='热加载配置项';

CREATE TABLE `t_reload_result` (
  `tag` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL,
  `identification` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '运行标识',
  `args` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `result` tinyint unsigned NOT NULL COMMENT '是否成功 ',
  `exception` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='热加载执行结果';

CREATE TABLE `t_repair` (
  `repair_id` bigint unsigned NOT NULL COMMENT '维修ID',
  `module_id` bigint unsigned NOT NULL COMMENT '模块ID',
  `enterprise_id` bigint unsigned DEFAULT NULL COMMENT '企业ID',
  `module_type` int NOT NULL COMMENT '模块类型',
  `repair_person` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '维修人',
  `repair_plant_id` bigint unsigned NOT NULL COMMENT '维修厂家',
  `attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '维修附件',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `repair_date` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '维修时间',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人ID',
  `update_user_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '更新人',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`repair_id`) USING BTREE,
  KEY `idx_module_id` (`module_id`) USING BTREE,
  KEY `idx_module_type` (`module_type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='维修表';

CREATE TABLE `t_repair_content` (
  `repair_content_id` bigint unsigned NOT NULL COMMENT '维修内容表ID',
  `repair_id` bigint unsigned NOT NULL COMMENT '维修表ID',
  `repair_content` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '维修内容',
  `repair_amount` decimal(9,2) NOT NULL COMMENT '维修费用',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`repair_content_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='车辆维修内容表';

CREATE TABLE `t_repair_plant` (
  `repair_plant_id` bigint unsigned NOT NULL COMMENT '维修厂家id',
  `repair_plant_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '名称',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `contact_name` varchar(20) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系人',
  `contact_phone` varchar(20) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系方式',
  `province_code` int unsigned DEFAULT NULL COMMENT '省份',
  `city_code` int unsigned DEFAULT NULL COMMENT '城市',
  `area_code` int unsigned DEFAULT NULL COMMENT '地区code',
  `address_area` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '地区名称',
  `address_detail` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '详细地址',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL,
  `update_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`repair_plant_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='业务资料-维修厂家';

CREATE TABLE `t_review` (
  `review_id` bigint unsigned NOT NULL COMMENT '审车表ID',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `enterprise_id` bigint unsigned DEFAULT NULL COMMENT '企业ID',
  `review_person` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '审车人',
  `review_amount` decimal(10,2) NOT NULL COMMENT '审车费用',
  `review_plant` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '审车地点',
  `remark` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `review_date` datetime NOT NULL COMMENT '审车时间',
  `deleted_flag` tinyint NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人ID',
  `update_user_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '更新人',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`review_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='车辆审车表';

CREATE TABLE `t_role` (
  `role_id` bigint unsigned NOT NULL COMMENT '主键',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `role_code` varchar(20) CHARACTER SET utf8 COLLATE utf8_general_ci NOT NULL COMMENT '角色代码',
  `role_name` varchar(20) CHARACTER SET utf8 COLLATE utf8_general_ci NOT NULL COMMENT '角色名称',
  `system_flag` tinyint NOT NULL DEFAULT '0' COMMENT '系统级角色标识',
  `remark` varchar(255) CHARACTER SET utf8 COLLATE utf8_general_ci DEFAULT NULL COMMENT '角色描述',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '创建时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`role_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_system_flag` (`system_flag`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb3 COMMENT='角色表';

CREATE TABLE `t_role_data_scope` (
  `id` bigint unsigned NOT NULL,
  `data_scope_type` int NOT NULL COMMENT '数据范围id',
  `view_type` int NOT NULL COMMENT '数据范围类型',
  `role_id` bigint unsigned NOT NULL COMMENT '角色id',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='角色-数据范围';

CREATE TABLE `t_role_employee` (
  `id` bigint unsigned NOT NULL COMMENT '主键id',
  `role_id` bigint unsigned NOT NULL COMMENT '角色id',
  `employee_id` bigint unsigned NOT NULL COMMENT '员工id',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`id`) USING BTREE,
  UNIQUE KEY `uk_role_employee` (`role_id`,`employee_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='角色-员工关联表';

CREATE TABLE `t_role_menu` (
  `role_menu_id` bigint unsigned NOT NULL COMMENT '主键id',
  `role_id` bigint unsigned NOT NULL COMMENT '角色id',
  `menu_id` bigint unsigned NOT NULL COMMENT '菜单id',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`role_menu_id`) USING BTREE,
  KEY `idx_role_id` (`role_id`) USING BTREE,
  KEY `idx_menu_id` (`menu_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='角色-菜单';

CREATE TABLE `t_serial_number` (
  `serial_number_id` bigint unsigned NOT NULL,
  `business_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '业务名称',
  `format` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '格式[yyyy]表示年,[mm]标识月,[dd]表示日,[nnn]表示三位数字',
  `rule_type` varchar(20) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '规则格式。none没有周期, year 年周期, month月周期, day日周期',
  `init_number` int unsigned NOT NULL DEFAULT '1' COMMENT '初始值',
  `step_random_range` int unsigned NOT NULL COMMENT '步长随机数',
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '备注',
  `last_number` bigint DEFAULT NULL COMMENT '上次产生的单号, 默认为空',
  `last_time` datetime DEFAULT NULL COMMENT '上次产生的单号时间',
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`serial_number_id`) USING BTREE,
  UNIQUE KEY `key_name` (`business_name`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='单号生成器定义表';

CREATE TABLE `t_serial_number_record` (
  `serial_number_id` bigint unsigned NOT NULL,
  `record_date` date NOT NULL COMMENT '记录日期',
  `last_number` bigint NOT NULL DEFAULT '0' COMMENT '最后更新值',
  `last_time` datetime NOT NULL COMMENT '最后更新时间',
  `count` bigint NOT NULL DEFAULT '0' COMMENT '更新次数',
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime DEFAULT CURRENT_TIMESTAMP,
  KEY `uk_generator` (`serial_number_id`,`record_date`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='单号生成器记录表';

CREATE TABLE `t_shipper` (
  `shipper_id` bigint unsigned NOT NULL COMMENT 'id',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司ID',
  `shipper_nature` tinyint NOT NULL DEFAULT '0' COMMENT '往来单位性质，0企业 1个人',
  `consignor` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '货主名称',
  `short_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '简称',
  `shipper_phone` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '往来机构电话',
  `access_key` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL,
  `tag_type` tinyint DEFAULT NULL COMMENT '标签',
  `grade` tinyint DEFAULT NULL COMMENT '等级',
  `fax` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '传真',
  `consignor_id` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '社会信用统一代码',
  `consignor_image` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '社会信用统一代码图片',
  `legal_person_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '法人',
  `legal_person_id_number` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '法人身份证号',
  `legal_person_phone` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '法人电话',
  `manager_id` bigint unsigned DEFAULT NULL COMMENT '负责人id',
  `customer_service_id` bigint unsigned DEFAULT NULL COMMENT '客服ID',
  `area` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '所在地区',
  `make_invoice_flag` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '是否需要开票',
  `tax_point` decimal(6,3) unsigned NOT NULL DEFAULT '0.000' COMMENT '税点',
  `deduct_tax_flag` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '是否扣税',
  `deduct_tax_ratio` decimal(5,2) unsigned NOT NULL DEFAULT '0.00' COMMENT '扣税比例',
  `account_period` int NOT NULL DEFAULT '0' COMMENT '账期',
  `address` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '详细地址',
  `remark` varchar(5000) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '备注',
  `attachment` varchar(5000) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '附件',
  `verify_flag` tinyint DEFAULT '0' COMMENT '校验状态',
  `audit_status` int NOT NULL COMMENT '审核状态',
  `audit_remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '备注',
  `mnemonic_code` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '助记码',
  `disable_flag` tinyint NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人id',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`shipper_id`) USING BTREE,
  KEY `manager_id` (`manager_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='货主';

CREATE TABLE `t_shipper_contact` (
  `contact_id` bigint unsigned NOT NULL COMMENT 'id',
  `shipper_id` bigint unsigned NOT NULL COMMENT '往来机构id',
  `contact_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '联系人名称',
  `contact_phone` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '联系人电话',
  `position` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '联系人岗位',
  `remark` varchar(5000) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '备注',
  `province_code` int unsigned DEFAULT NULL COMMENT '省份',
  `province_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '省份名称',
  `city_code` int unsigned DEFAULT NULL COMMENT '市',
  `city_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '城市名',
  `district_code` int unsigned DEFAULT NULL COMMENT '区县',
  `district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '区县名',
  `address` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '详细地址',
  `default_flag` tinyint NOT NULL DEFAULT '0' COMMENT '默认标识',
  `deleted_flag` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`contact_id`) USING BTREE,
  KEY `idx_shipper_id` (`shipper_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='货主联系人信息表';

CREATE TABLE `t_shipper_enterprise` (
  `id` bigint unsigned NOT NULL COMMENT '主键ID',
  `shipper_id` bigint unsigned NOT NULL COMMENT '货主ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '所属公司',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`id`) USING BTREE,
  UNIQUE KEY `uk_shipper_enterprise` (`shipper_id`,`enterprise_id`) USING BTREE,
  KEY `idx_shipper_id` (`shipper_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='货主与公司关联表';

CREATE TABLE `t_shipper_invoice` (
  `invoice_id` bigint unsigned NOT NULL COMMENT 'id',
  `shipper_id` bigint unsigned NOT NULL COMMENT '往来机构id',
  `invoice_no` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '纳税人识别号',
  `invoice_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开票抬头',
  `invoice_phone` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开票电话',
  `invoice_bank_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开票银行',
  `invoice_bank_account` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '银行账号',
  `invoice_bank_no` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开户行号',
  `invoice_bank_address` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开户行地址',
  `loan_card_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '中征码',
  `invoice_address` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开票地址',
  `attachment` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '附件',
  `disable_flag` tinyint NOT NULL DEFAULT '0' COMMENT '禁用标识',
  `deleted_flag` tinyint NOT NULL DEFAULT '0' COMMENT '删除标识',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`invoice_id`) USING BTREE,
  KEY `idx_shipper_id` (`shipper_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='货主开票信息';

CREATE TABLE `t_shipper_mail_address` (
  `mail_address_id` bigint unsigned NOT NULL COMMENT 'id',
  `shipper_id` bigint unsigned NOT NULL COMMENT '往来机构id',
  `receive_person` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '收件人',
  `receive_person_phone` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '收件人电话',
  `receive_province_code` int unsigned DEFAULT NULL COMMENT '省份',
  `receive_province_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '省份名称',
  `receive_city_code` int unsigned DEFAULT NULL COMMENT '市',
  `receive_city_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '城市名',
  `receive_district_code` int unsigned DEFAULT NULL COMMENT '区县',
  `receive_district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '区县名',
  `receive_address` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '详细地址',
  `deleted_flag` tinyint NOT NULL DEFAULT '0' COMMENT '删除标识',
  `default_flag` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '默认标识',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`mail_address_id`) USING BTREE,
  KEY `idx_shipper_id` (`shipper_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='货主收件地址';

CREATE TABLE `t_shipper_payment_way` (
  `payment_way_id` bigint unsigned NOT NULL COMMENT 'id',
  `shipper_id` bigint unsigned NOT NULL COMMENT '往来机构id',
  `payment_type` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '支付方式',
  `bank_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '银行名称',
  `bank_branch_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '开户支行名称',
  `account_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '账户名',
  `account_number` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '账号',
  `pay_image` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '付款二维码等图片信息',
  `receive_image` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '收款二维码等图片信息',
  `public_account_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否为公户',
  `attachment` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '附件',
  `default_flag` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '是否默认',
  `deleted_flag` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`payment_way_id`) USING BTREE,
  KEY `idx_shipper_id` (`shipper_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='货主支付方式';

CREATE TABLE `t_shipper_principal` (
  `principal_id` bigint unsigned NOT NULL COMMENT 'id',
  `shipper_id` bigint unsigned NOT NULL COMMENT '往来机构id',
  `employee_id` bigint unsigned NOT NULL COMMENT '员工ID',
  `type` int NOT NULL COMMENT '类型 1客服',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`principal_id`) USING BTREE,
  KEY `idx_shipper_id` (`shipper_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='货主负责人表';

CREATE TABLE `t_shipper_track` (
  `track_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `employee_id` bigint unsigned NOT NULL COMMENT '员工id',
  `shipper_id` bigint unsigned NOT NULL COMMENT '货主ID',
  `track_way` tinyint(1) NOT NULL COMMENT '跟进方式',
  `interviewee_name` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL COMMENT '被拜访人名称',
  `track_time` datetime NOT NULL COMMENT '跟进时间',
  `track_content` varchar(5000) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '跟进内容',
  `next_track_time` datetime DEFAULT NULL COMMENT '下次跟进时间',
  `remark` varchar(5000) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '备注',
  `attachment` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci DEFAULT NULL COMMENT '附件',
  `ip` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT 'ip',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`track_id`) USING BTREE,
  KEY `idx_contact_company_id` (`shipper_id`) USING BTREE,
  KEY `idx_employee_id` (`employee_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='货主跟进记录表';

CREATE TABLE `t_shipper_type` (
  `type_id` bigint unsigned NOT NULL,
  `shipper_id` bigint unsigned NOT NULL COMMENT '往来机构id',
  `shipper_type` tinyint unsigned NOT NULL DEFAULT '0' COMMENT '往来机构类型 0：客户 1工厂',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`type_id`) USING BTREE,
  UNIQUE KEY `uk_org_id_type` (`shipper_id`,`shipper_type`) USING BTREE,
  KEY `idx_contact_org_id` (`shipper_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci COMMENT='货主类型';

CREATE TABLE `t_sms_record` (
  `record_id` bigint unsigned NOT NULL,
  `sms_type` tinyint NOT NULL COMMENT '短信类型 ',
  `sms_type_desc` varchar(20) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '短信类型说明',
  `sms_sub_type` tinyint NOT NULL COMMENT '短信子类型',
  `sms_sub_type_desc` varchar(20) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '短信子类型说明',
  `content` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '短信内容',
  `extra_data` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '额外数据',
  `phone` varchar(11) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '手机号',
  `service_record_id` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '服务商id',
  `success_flag` tinyint(1) NOT NULL COMMENT '是否成功',
  `receive_time` datetime DEFAULT NULL COMMENT '接收时间',
  `error_msg` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`record_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='短信记录';

CREATE TABLE `t_system_config` (
  `system_config_id` bigint unsigned NOT NULL COMMENT '主键',
  `config_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '参数名字',
  `config_key` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '参数key',
  `config_value` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL,
  `remark` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  `update_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '上次修改时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`system_config_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='系统参数配置';

CREATE TABLE `t_table_column` (
  `table_column_id` bigint unsigned NOT NULL,
  `user_id` bigint unsigned NOT NULL COMMENT '用户id',
  `table_id` int NOT NULL COMMENT '表格id',
  `columns` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '具体的表格列，存入的json',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`table_column_id`) USING BTREE,
  UNIQUE KEY `uni_employee_table` (`user_id`,`table_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='表格列自定义配置';

CREATE TABLE `t_transport_route` (
  `transport_route_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `transport_route_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '运输路线名称',
  `transport_route_type` bigint unsigned NOT NULL COMMENT '运输路线类型',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `mileage` decimal(11,2) NOT NULL DEFAULT '0.00' COMMENT '里程',
  `disabled_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '禁用状态',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`transport_route_id`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='运输路线';

CREATE TABLE `t_transport_route_path` (
  `transport_route_path_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `transport_route_id` bigint unsigned NOT NULL COMMENT '运输路线ID',
  `type` int NOT NULL COMMENT '运输路线名称',
  `province` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '省份',
  `province_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '省份名称',
  `city` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '市',
  `city_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '城市名称',
  `district` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县',
  `district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县名称',
  `address` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '详细地址',
  `contact_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系人',
  `contact_phone` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系电话',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`transport_route_path_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='运输路线地点信息';

CREATE TABLE `t_vehicle` (
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `business_mode` tinyint NOT NULL COMMENT '经营方式',
  `shorthand` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '速记码',
  `vehicle_number` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '车牌号',
  `province` int unsigned DEFAULT NULL,
  `province_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `city` int unsigned DEFAULT NULL,
  `city_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `district` int unsigned DEFAULT NULL COMMENT '车籍地地区编码',
  `district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '车籍地地区名称',
  `vehicle_plate_color_code` int DEFAULT NULL COMMENT '车牌颜色代码',
  `vehicle_type` varchar(35) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '车辆类型代码',
  `gross_mass` decimal(9,2) DEFAULT '0.00' COMMENT '总质量',
  `vehicle_tonnage` decimal(9,2) DEFAULT '0.00' COMMENT '核定载质量',
  `curb_weight` decimal(9,2) NOT NULL DEFAULT '0.00' COMMENT '整备质量',
  `traction_weight` decimal(9,2) NOT NULL DEFAULT '0.00' COMMENT '准牵引质量',
  `gabarite` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '外廓尺寸',
  `owner` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '所属人',
  `owner_type` int DEFAULT NULL COMMENT '所属人性质',
  `vin` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '车辆识别代码',
  `license_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '车辆行驶证档案编号',
  `nature` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '使用性质',
  `engine_number` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '发动机号',
  `vehicle_registration_certificate_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '机动车登记证书编号',
  `vehicle_energy_type` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '车辆能源类型',
  `bracket_id` bigint unsigned DEFAULT NULL COMMENT '托架车号',
  `driving_license_attachment` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '行驶证附件',
  `issuing_organizations` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '发证机关',
  `register_date` datetime DEFAULT NULL COMMENT '行驶证注册日期',
  `issue_date` datetime DEFAULT NULL COMMENT '行驶证发证日期',
  `expire_date` datetime DEFAULT NULL COMMENT '行驶证到期日期',
  `driving_license_ectype_attachment` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '副本附件',
  `road_transport_certificate_number` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '道路运输证号',
  `road_transport_certificate_attachment` text CHARACTER SET utf16le COLLATE utf16le_general_ci COMMENT '道路运输证附件',
  `road_transport_business_license_number` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '道路运输经营许可证号',
  `road_transport_certificate_expire_date` datetime DEFAULT NULL COMMENT '道路运输证到期时间',
  `road_transport_certificate_start_date` datetime DEFAULT NULL COMMENT '道运证有效期开始日期',
  `vehicle_audit_expire_date` datetime DEFAULT NULL COMMENT '车辆审验到期时间',
  `rely_enterprise_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '挂靠企业名称',
  `rely_enterprise_attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '挂靠企业协议附件',
  `rely_enterprise_expire_date` datetime DEFAULT NULL COMMENT '挂靠到期时间',
  `rely_enterprise_business_license_attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '挂靠企业营业执照-附件',
  `rely_enterprise_unified_social_credit_code` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '挂靠企业营业统一社会信用代码',
  `rely_enterprise_road_transport_business_license_number` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '挂靠企业-道路运输经营许可证号',
  `rely_enterprise_road_transport_business_license_attachment` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '挂靠企业-道路运输经营许可证附件',
  `rely_enterprise_road_transport_business_license_issue_date` datetime DEFAULT NULL COMMENT '挂靠企业-道路运输经营许可证-发证日期',
  `rely_enterprise_road_transport_business_license_expire_date` datetime DEFAULT NULL COMMENT '挂靠企业-道路运输经营许可证-结束日期',
  `manager_id` bigint unsigned DEFAULT NULL COMMENT '负责人ID',
  `model` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '品牌型号',
  `receive_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '收款人姓名',
  `receive_bank_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '收款人银行',
  `receive_bank_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '收款人银行账号',
  `remark` varchar(500) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `audit_remark` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '审核备注',
  `audit_status` tinyint NOT NULL DEFAULT '1' COMMENT '审核状态 1待审核  2审核通过  3审核驳回',
  `disabled_flag` tinyint NOT NULL DEFAULT '0' COMMENT '禁用状态：0没禁用，1禁用',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL,
  `create_user_type` tinyint NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `update_user_id` bigint unsigned DEFAULT NULL COMMENT '更新人ID',
  `update_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`vehicle_id`) USING BTREE,
  KEY `vehicle_type_index` (`vehicle_type`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='车辆表';

CREATE TABLE `t_vehicle_enterprise` (
  `vehicle_enterprise_id` bigint unsigned NOT NULL COMMENT 'ID',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆ID',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业ID',
  `business_mode` tinyint NOT NULL COMMENT '经营方式',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`vehicle_enterprise_id`) USING BTREE,
  UNIQUE KEY `uk_vehicle_id` (`vehicle_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='车辆企业';

CREATE TABLE `t_waybill` (
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单唯一ID',
  `waybill_number` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '运单号',
  `split_transport_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否分段运输',
  `order_id` bigint unsigned NOT NULL COMMENT '订单id',
  `shipper_id` bigint unsigned NOT NULL COMMENT '货主id',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `order_type` tinyint NOT NULL DEFAULT '0' COMMENT '运单类型 1普通 2网路 3安联',
  `tax_point` decimal(20,4) NOT NULL DEFAULT '4.0000' COMMENT '税点',
  `nft_enterprise_id` bigint unsigned DEFAULT NULL COMMENT '网路货运企业id',
  `lead_seal_number` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '铅封',
  `container_number` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '集装箱号',
  `waybill_status` int NOT NULL DEFAULT '10' COMMENT '运单状态 10待接单 20运输中 30运输完成 50作废',
  `audit_status` int NOT NULL DEFAULT '1' COMMENT '审核状态',
  `settle_type` tinyint NOT NULL COMMENT '结算类型 10司机 20车队',
  `settle_mode` tinyint DEFAULT NULL COMMENT '结算方式 10到付 20月结',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆id',
  `fleet_id` bigint unsigned DEFAULT NULL COMMENT '车队id',
  `submit_receive_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否提交应收核算',
  `receive_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '应收总金额',
  `payable_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '应付总金额',
  `salary_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '工资',
  `car_cost_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '车辆费用',
  `paid_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '已支付金额',
  `profit_amount` decimal(20,4) DEFAULT NULL COMMENT '利润金额',
  `payable_cash_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '应付现金金额',
  `cash_pay_status` tinyint NOT NULL DEFAULT '0' COMMENT '现金付款状态',
  `payable_oil_card_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '应付油卡金额',
  `oil_card_pay_status` tinyint NOT NULL DEFAULT '0' COMMENT '油卡付款状态',
  `pay_status` tinyint NOT NULL DEFAULT '0' COMMENT '付款状态',
  `remark` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci COMMENT '备注',
  `deliver_goods_time` datetime DEFAULT NULL COMMENT '发货时间',
  `receive_goods_time` datetime DEFAULT NULL COMMENT '收货时间',
  `load_pound_list_quantity` decimal(20,3) DEFAULT NULL COMMENT '装货磅单重量',
  `unload_pound_list_quantity` decimal(20,3) DEFAULT NULL COMMENT '卸货磅单重量',
  `sign_pound_list_quantity` decimal(20,3) DEFAULT NULL COMMENT '签收磅单重量',
  `load_time` datetime NOT NULL COMMENT '装/卸货时间',
  `unload_time` datetime DEFAULT NULL COMMENT '卸货时间',
  `complete_time` datetime DEFAULT NULL COMMENT '完成时间',
  `route_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '路线名字',
  `distance` bigint NOT NULL DEFAULT '0' COMMENT '运输距离',
  `receipt_attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '回单',
  `truck_order_attachment` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '派车单',
  `business_date` datetime DEFAULT NULL COMMENT '业务日期，账单月份',
  `transport_mode` int NOT NULL DEFAULT '0' COMMENT '运输方式 10长途 20短驳内部 30短驳外部',
  `flow_instance_id` bigint unsigned DEFAULT NULL COMMENT '流程实例id',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名称',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`waybill_id`) USING BTREE,
  UNIQUE KEY `uk_waybill_number` (`waybill_number`) USING BTREE,
  KEY `idx_enterprise_id` (`enterprise_id`) USING BTREE,
  KEY `idx_driver_id` (`driver_id`) USING BTREE,
  KEY `idx_vehicle_id` (`vehicle_id`) USING BTREE,
  KEY `idx_order_type` (`order_type`) USING BTREE,
  KEY `idx_waybill_status` (`waybill_status`) USING BTREE,
  KEY `idx_shipper_id` (`shipper_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='运单';

CREATE TABLE `t_waybill_cost` (
  `waybill_cost_id` bigint unsigned NOT NULL COMMENT '主键',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单id',
  `cost_item_id` bigint unsigned NOT NULL COMMENT '费用项id',
  `cost_item_type` tinyint NOT NULL COMMENT '费用项类型',
  `cost_item_category` tinyint DEFAULT NULL COMMENT '费用项分类',
  `cost_item_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '费用项名称',
  `cost_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '费用',
  `paid_cost_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '已支付金额',
  `remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`waybill_cost_id`) USING BTREE,
  KEY `idx_waybill_id` (`waybill_id`) USING BTREE,
  KEY `idx_cost_item_id` (`cost_item_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='运单-费用项';

CREATE TABLE `t_waybill_exception` (
  `exception_id` bigint unsigned NOT NULL COMMENT '异常ID',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单ID',
  `exception_type` int NOT NULL COMMENT '异常类型 10装货地点位置异常 20卸货地点位置异常',
  `exception_message` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '异常描述',
  `deleted_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '删除状态',
  `create_user_type` int NOT NULL COMMENT '创建人类型',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名称',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`exception_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='运单异常';

CREATE TABLE `t_waybill_goods` (
  `waybill_goods_id` bigint unsigned NOT NULL COMMENT '主键',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单id',
  `order_id` bigint unsigned NOT NULL COMMENT '订单id',
  `order_goods_id` bigint unsigned NOT NULL COMMENT '运单货物项目id',
  `goods_type` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '货物类型',
  `goods_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '货物名称',
  `goods_quantity` decimal(20,3) NOT NULL COMMENT '货物量',
  `goods_unit` tinyint NOT NULL,
  `remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`waybill_goods_id`) USING BTREE,
  KEY `idx_waybill_id` (`waybill_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='运单-货物';

CREATE TABLE `t_waybill_oil_card_recharge_apply` (
  `recharge_apply_id` bigint unsigned NOT NULL COMMENT 'ID',
  `recharge_apply_no` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '充值单号',
  `order_type` tinyint NOT NULL COMMENT '单据类型',
  `enterprise_id` bigint unsigned NOT NULL COMMENT '企业id',
  `nft_enterprise_id` bigint unsigned NOT NULL DEFAULT '0' COMMENT '网货企业id',
  `master_oil_card_enterprise_id` bigint unsigned NOT NULL COMMENT '油卡主卡的所属公司',
  `oil_card_id` bigint unsigned NOT NULL COMMENT '油卡ID',
  `oil_card_no` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '油卡卡号',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单ID',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机id',
  `vehicle_id` bigint unsigned NOT NULL COMMENT '车辆id',
  `amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '充值金额',
  `nft_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '网络货运费',
  `verification_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否核销',
  `verification_attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '核销附件',
  `verification_remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '核销备注',
  `verification_user_id` bigint unsigned DEFAULT NULL COMMENT '核销人',
  `verification_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '核销人名称',
  `verification_time` datetime DEFAULT NULL COMMENT '核销时间',
  `recharge_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否充值',
  `recharge_attachment` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '充值附件',
  `recharge_user_id` bigint unsigned DEFAULT NULL COMMENT '充值人',
  `recharge_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '充值人名称',
  `recharge_time` datetime DEFAULT NULL COMMENT '充值时间',
  `remark` varchar(2000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `audit_status` int NOT NULL DEFAULT '1' COMMENT '审核状态',
  `flow_instance_id` bigint unsigned DEFAULT NULL COMMENT '流程实例id',
  `add_pre_distribution_balance_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '是否增加油卡预分配金额',
  `reduce_pre_distribution_balance_flag` tinyint(1) NOT NULL DEFAULT '0' COMMENT '是否减少油卡预分配金额',
  `disabled_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否作废',
  `disabled_remark` varchar(2000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '作废备注',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `master_oil_card_id` bigint unsigned DEFAULT NULL COMMENT '油卡主卡ID',
  `master_oil_card_no` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '油卡主卡卡号',
  `master_oil_card_enterprise_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '油卡主卡公司名称',
  `oil_card_nft_flag` tinyint NOT NULL DEFAULT '0' COMMENT '是否选择了中邦油卡',
  PRIMARY KEY (`recharge_apply_id`) USING BTREE,
  KEY `idx_waybill_id` (`waybill_id`) USING BTREE,
  KEY `idx_oil_card_id` (`oil_card_id`) USING BTREE,
  KEY `idx_driver_id` (`driver_id`) USING BTREE,
  KEY `idx_vehicle_id` (`vehicle_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='油卡充值申请表';

CREATE TABLE `t_waybill_path` (
  `waybill_path_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `waybill_id` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '运单ID',
  `type` int NOT NULL COMMENT '运输路线类型',
  `province` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '省份',
  `province_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '省份名称',
  `city` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '市',
  `city_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '城市名称',
  `district` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县',
  `district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县名称',
  `address` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '详细地址',
  `contact_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系人',
  `contact_phone` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '联系电话',
  `longitude` decimal(20,6) DEFAULT NULL COMMENT '纬度',
  `latitude` decimal(20,6) DEFAULT NULL COMMENT '经度',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`waybill_path_id`) USING BTREE,
  KEY `idx_waybill_id` (`waybill_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='运单的地点信息表';

CREATE TABLE `t_waybill_receive_cost` (
  `waybill_receive_cost_id` bigint unsigned NOT NULL COMMENT '主键',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单id',
  `cost_item_id` bigint unsigned NOT NULL COMMENT '费用项id',
  `cost_item_type` tinyint NOT NULL COMMENT '费用项类型',
  `cost_item_category` tinyint DEFAULT NULL COMMENT '费用项分类',
  `cost_item_name` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '费用项名称',
  `cost_amount` decimal(20,4) NOT NULL DEFAULT '0.0000' COMMENT '费用',
  `remark` varchar(1000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '备注',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`waybill_receive_cost_id`) USING BTREE,
  KEY `idx_waybill_id` (`waybill_id`) USING BTREE,
  KEY `idx_cost_item_id` (`cost_item_id`) USING BTREE,
  KEY `uk_order_waybill_cost_id` (`waybill_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='运单-应收费用';

CREATE TABLE `t_waybill_split_transport` (
  `split_transport_id` bigint unsigned NOT NULL COMMENT '主键ID',
  `waybill_id` bigint unsigned NOT NULL COMMENT '运单ID',
  `driver_id` bigint unsigned NOT NULL COMMENT '司机ID',
  `province` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '省份',
  `province_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '省份名称',
  `city` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '市',
  `city_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '城市名称',
  `district` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县',
  `district_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '区县名称',
  `address` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '详细地址',
  `update_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  `create_time` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`split_transport_id`) USING BTREE,
  KEY `idx_waybill_id` (`waybill_id`) USING BTREE,
  KEY `idx_driver_id` (`driver_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='运单-分段运输地点信息表';

CREATE TABLE `t_waybill_voucher` (
  `waybill_voucher_id` bigint unsigned NOT NULL,
  `waybill_id` bigint unsigned DEFAULT NULL COMMENT '运单id',
  `type` tinyint DEFAULT NULL COMMENT '凭证类型 1装货 2卸货 101装箱 102卸箱',
  `attachment` varchar(2000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '凭证附件',
  `scene_attachment` varchar(2000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '人车合影',
  `pound_list_attachment` varchar(2000) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '磅单',
  `location` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '位置',
  `longitude` decimal(20,6) DEFAULT NULL COMMENT '纬度',
  `latitude` decimal(20,6) DEFAULT NULL COMMENT '经度',
  `adcode` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci DEFAULT NULL COMMENT '地区code',
  `create_user_id` bigint unsigned NOT NULL COMMENT '创建人ID',
  `create_user_name` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人名称',
  `create_user_type` int NOT NULL COMMENT '创建人类型',
  `create_user_type_desc` varchar(100) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '创建人类型描述',
  `create_time` datetime DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  PRIMARY KEY (`waybill_voucher_id`) USING BTREE,
  UNIQUE KEY `uk_type_waybill` (`waybill_id`,`type`) USING BTREE,
  KEY `idx_waybill_id` (`waybill_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci COMMENT='运单-凭证';

SET FOREIGN_KEY_CHECKS = 1;
