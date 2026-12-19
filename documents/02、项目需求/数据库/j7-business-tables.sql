-- =====================================================================
-- J7 三模块业务实现 - 缺失表补建脚本（zo_tms 库）
-- 作者：Drums小白
-- 说明：仅创建业务运行必需且当前库中可能缺失的表；已存在的表不会重建。
--       油卡相关表 t_oil_card / t_oil_card_balance_record 若已建过请勿重复执行。
-- =====================================================================

-- 1. 消息通知表（tms-j7-notify）
CREATE TABLE IF NOT EXISTS `t_msg` (
    `msg_id`        BIGINT       NOT NULL COMMENT '消息id',
    `enterprise_id` BIGINT       NULL COMMENT '企业id',
    `msg_type`      INT          NULL COMMENT '消息类型 100审批 200货主 300司机 400挂车 500车辆 600订单 700合同 800应收账款',
    `msg_sub_type`  INT          NULL COMMENT '消息子类型（主类型x10顺延）',
    `receiver_type` INT          NULL COMMENT '接收者类型 1后管 2货主 3司机',
    `receiver_id`   BIGINT       NULL COMMENT '接收者id',
    `data_id`       VARCHAR(64)  NULL COMMENT '相关数据id',
    `title`         VARCHAR(200) NULL COMMENT '标题',
    `content`       TEXT         NULL COMMENT '内容',
    `read_flag`     TINYINT(1)   NOT NULL DEFAULT 0 COMMENT '是否已读 0未读 1已读',
    `read_time`     DATETIME     NULL COMMENT '已读时间',
    `update_time`   DATETIME     NULL COMMENT '更新时间',
    `create_time`   DATETIME     NULL COMMENT '创建时间',
    PRIMARY KEY (`msg_id`),
    KEY `idx_receiver` (`receiver_type`, `receiver_id`, `read_flag`)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COMMENT = '通知消息表';

-- 2. 通知公告表
CREATE TABLE IF NOT EXISTS `t_notice` (
    `notice_id`              BIGINT       NOT NULL COMMENT '通知公告id',
    `notice_type_id`         BIGINT       NULL COMMENT '类型id（关联 t_notice_type）',
    `notice_push_type`       INT          NULL COMMENT '推送类型 1平台推送 2司机推送',
    `enterprise_id`          BIGINT       NULL COMMENT '企业id',
    `title`                  VARCHAR(200) NULL COMMENT '标题',
    `all_visible_flag`       TINYINT(1)   NULL DEFAULT 1 COMMENT '是否全部可见',
    `scheduled_publish_flag` TINYINT(1)   NULL DEFAULT 0 COMMENT '是否定时发布',
    `publish_time`           DATETIME     NULL COMMENT '发布时间',
    `content_text`           TEXT         NULL COMMENT '文本内容',
    `content_html`           LONGTEXT     NULL COMMENT 'html内容',
    `attachment`             VARCHAR(500) NULL COMMENT '附件',
    `page_view_count`        INT          NULL DEFAULT 0 COMMENT '页面浏览量pv',
    `user_view_count`        INT          NULL DEFAULT 0 COMMENT '用户浏览量uv',
    `source`                 VARCHAR(100) NULL COMMENT '来源',
    `author`                 VARCHAR(50)  NULL COMMENT '作者',
    `document_number`        VARCHAR(100) NULL COMMENT '文号',
    `deleted_flag`           TINYINT(1)   NOT NULL DEFAULT 0 COMMENT '是否删除',
    `create_user_id`         BIGINT       NULL COMMENT '创建人',
    `update_time`            DATETIME     NULL COMMENT '更新时间',
    `create_time`            DATETIME     NULL COMMENT '创建时间',
    PRIMARY KEY (`notice_id`),
    KEY `idx_publish` (`publish_time`)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COMMENT = 'OA-通知公告表';

-- 3. 通知类型表
CREATE TABLE IF NOT EXISTS `t_notice_type` (
    `notice_type_id`   BIGINT       NOT NULL COMMENT '通知类型id',
    `notice_type_name` VARCHAR(100) NULL COMMENT '类型名称',
    `create_time`      DATETIME     NULL COMMENT '创建时间',
    `update_time`      DATETIME     NULL COMMENT '更新时间',
    PRIMARY KEY (`notice_type_id`)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COMMENT = '通知类型表';

-- 4. 通知公告浏览记录表（复合主键）
CREATE TABLE IF NOT EXISTS `t_notice_view_record` (
    `notice_id`        BIGINT       NOT NULL COMMENT '通知公告id',
    `employee_id`      BIGINT       NOT NULL COMMENT '员工id',
    `page_view_count`  INT          NULL DEFAULT 1 COMMENT '查看次数',
    `first_ip`         VARCHAR(50)  NULL COMMENT '首次ip',
    `first_user_agent` VARCHAR(255) NULL COMMENT '首次设备标识',
    `last_ip`          VARCHAR(50)  NULL COMMENT '最后一次ip',
    `last_user_agent`  VARCHAR(255) NULL COMMENT '最后一次设备标识',
    `create_time`      DATETIME     NULL COMMENT '创建时间',
    `update_time`      DATETIME     NULL COMMENT '更新时间',
    PRIMARY KEY (`notice_id`, `employee_id`)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COMMENT = 'OA-通知公告浏览记录表';

-- 5. 通知公告可见范围表
CREATE TABLE IF NOT EXISTS `t_notice_visible_range` (
    `notice_id`   BIGINT     NOT NULL COMMENT '资讯id',
    `data_type`   INT        NOT NULL COMMENT '数据类型 1员工 2部门',
    `data_id`     BIGINT     NOT NULL COMMENT '员工或部门id',
    `create_time` DATETIME   NULL COMMENT '创建时间',
    UNIQUE KEY `uk_notice_data` (`notice_id`, `data_type`, `data_id`)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COMMENT = 'OA-通知公告可见范围表';

-- 6. ETC 表（tms-j7-oilcard）
CREATE TABLE IF NOT EXISTS `t_etc` (
    `etc_id`         BIGINT       NOT NULL AUTO_INCREMENT COMMENT 'ETC id',
    `etc_no`         VARCHAR(100) NOT NULL COMMENT 'ETC 编号',
    `enterprise_id`  BIGINT       NULL COMMENT '所属公司',
    `user_id`        BIGINT       NULL COMMENT '使用司机',
    `use_vehicle_id` BIGINT       NULL COMMENT '绑定车辆',
    `password`       VARCHAR(100) NULL COMMENT '密码',
    `disabled_flag`  TINYINT(1)   NULL DEFAULT 0 COMMENT '禁用状态 0启用 1禁用',
    `remark`         VARCHAR(255) NULL COMMENT '备注',
    `deleted_flag`   TINYINT(1)   NOT NULL DEFAULT 0 COMMENT '逻辑删除 0正常 1删除',
    `create_user_id` BIGINT       NULL COMMENT '创建人id',
    `create_time`    DATETIME     NULL COMMENT '创建时间',
    `update_time`    DATETIME     NULL COMMENT '更新时间',
    PRIMARY KEY (`etc_id`),
    UNIQUE KEY `uk_etc_no` (`etc_no`)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COMMENT = 'ETC 表';

-- 7. 油卡流水表（如库中已有请跳过）
CREATE TABLE IF NOT EXISTS `t_oil_card_balance_record` (
    `balance_record_id` BIGINT       NOT NULL COMMENT '流水id（雪花）',
    `balance_record_no` VARCHAR(50)  NULL COMMENT '流水编号',
    `oil_card_id`       BIGINT       NOT NULL COMMENT '油卡id',
    `oil_card_type`     INT          NULL COMMENT '油卡类型 1主卡 2副卡',
    `record_type`       INT          NULL COMMENT '记录类型 1充值 2消耗 6分配副卡 7圈回',
    `record_type_desc`  VARCHAR(50)  NULL COMMENT '记录类型描述',
    `before_balance`    DECIMAL(12, 2) NULL COMMENT '变动前余额',
    `change_balance`    DECIMAL(12, 2) NULL COMMENT '变动金额',
    `after_balance`     DECIMAL(12, 2) NULL COMMENT '变动后余额',
    `related_record_id` BIGINT       NULL COMMENT '关联流水id',
    `remark`            VARCHAR(255) NULL COMMENT '备注',
    `transaction_time`  DATETIME     NULL COMMENT '交易时间',
    `create_user_id`    BIGINT       NULL COMMENT '创建人id',
    `create_user_name`  VARCHAR(50)  NULL COMMENT '创建人',
    PRIMARY KEY (`balance_record_id`),
    KEY `idx_card` (`oil_card_id`, `record_type`, `transaction_time`)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COMMENT = '油卡余额变动流水表';

-- 8. 油卡表（如库中已有请跳过）
CREATE TABLE IF NOT EXISTS `t_oil_card` (
    `oil_card_id`              BIGINT       NOT NULL AUTO_INCREMENT COMMENT '油卡id',
    `master_oil_card_id`       BIGINT       NULL DEFAULT 0 COMMENT '主卡id（0=本卡是主卡）',
    `oil_card_no`              VARCHAR(100) NOT NULL COMMENT '油卡号',
    `enterprise_id`            BIGINT       NULL COMMENT '所属公司',
    `type`                     INT          NULL COMMENT '类型 1主卡 2副卡',
    `fuel_type`                INT          NULL COMMENT '燃料类型 1柴油 2汽油',
    `brand`                    VARCHAR(50)  NULL COMMENT '品牌（字典 OIL-CARD-BRAND）',
    `purpose`                  VARCHAR(100) NULL COMMENT '用途',
    `receive_user_id`          BIGINT       NULL COMMENT '领卡人',
    `use_driver_id`            BIGINT       NULL COMMENT '持卡司机',
    `use_vehicle_id`           BIGINT       NULL COMMENT '持卡车辆',
    `use_time`                 DATETIME     NULL COMMENT '持卡时间',
    `begin_balance`            DECIMAL(12, 2) NULL DEFAULT 0 COMMENT '期初余额',
    `balance`                  DECIMAL(12, 2) NULL DEFAULT 0 COMMENT '当前余额',
    `pre_distribution_balance` DECIMAL(12, 2) NULL DEFAULT 0 COMMENT '待分配金额',
    `pre_recharge_amount`      DECIMAL(12, 2) NULL DEFAULT 0 COMMENT '计划充值金额',
    `password`                 VARCHAR(100) NULL COMMENT '密码',
    `remark`                   VARCHAR(255) NULL COMMENT '备注',
    `fixed_point_flag`         TINYINT(1)   NULL DEFAULT 0 COMMENT '是否定点加油',
    `disabled_flag`            TINYINT(1)   NULL DEFAULT 0 COMMENT '禁用状态 0启用 1禁用',
    `deleted_flag`             TINYINT(1)   NOT NULL DEFAULT 0 COMMENT '逻辑删除',
    `create_user_id`           BIGINT       NULL COMMENT '创建人id',
    `create_user_name`         VARCHAR(50)  NULL COMMENT '创建人',
    `update_time`              DATETIME     NULL COMMENT '更新时间',
    `create_time`              DATETIME     NULL COMMENT '创建时间',
    PRIMARY KEY (`oil_card_id`),
    UNIQUE KEY `uk_oil_card_no` (`oil_card_no`)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COMMENT = '油卡表';
