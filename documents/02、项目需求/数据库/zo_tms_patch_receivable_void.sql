USE zo_tms;

-- 已有数据库补充收款单作废原因，保留原来的对账备注。
SET @add_receivable_delete_remark = IF(
    EXISTS (
        SELECT 1
        FROM information_schema.columns
        WHERE table_schema = DATABASE()
          AND table_name = 't_receive_order'
          AND column_name = 'delete_remark'
    ),
    'DO 0',
    'ALTER TABLE t_receive_order ADD COLUMN delete_remark VARCHAR(1000) DEFAULT NULL COMMENT ''作废原因'''
);
PREPARE receivable_schema_patch FROM @add_receivable_delete_remark;
EXECUTE receivable_schema_patch;
DEALLOCATE PREPARE receivable_schema_patch;
