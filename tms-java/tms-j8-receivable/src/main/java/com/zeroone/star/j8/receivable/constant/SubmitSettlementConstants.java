package com.zeroone.star.j8.receivable.constant;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：提交核算 常量
 * </p>
 * <p>状态码值、单号规则、导出文件名等集中在此维护，避免散落在各层里</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
public final class SubmitSettlementConstants {

    private SubmitSettlementConstants() {
    }

    /**
     * 运单状态：运输完成，允许提交核算
     */
    public static final int WAYBILL_STATUS_COMPLETED = 30;

    /**
     * 运单状态：作废
     */
    public static final int WAYBILL_STATUS_VOID = 50;

    /**
     * 运单审核状态：审核通过。
     * 库表上 t_waybill.audit_status 没有枚举注释，按平台审核状态约定取 1 待审核 / 2 审核通过 / 3 驳回，
     * 如运单服务的码值与此不同，只改这一个常量。
     */
    public static final int WAYBILL_AUDIT_APPROVED = 2;

    /**
     * 运单提交标记：未提交
     */
    public static final int SUBMIT_RECEIVE_FLAG_NO = 0;

    /**
     * 运单提交标记：已提交
     */
    public static final int SUBMIT_RECEIVE_FLAG_YES = 1;

    /**
     * 收款单对账状态：待对账（表默认值 1），只有这个状态才允许并入
     */
    public static final int CHECK_STATUS_UNCHECKED = 1;

    /**
     * 收款单逻辑删除标记：未删除
     */
    public static final int DELETED_FLAG_NO = 0;

    /**
     * 收款单是否需要开票：不需要（提交核算入口强制写 0）
     */
    public static final int MAKE_INVOICE_FLAG_NO = 0;

    /**
     * 收款单是否需要开票：需要（提交核算并开票入口强制写 1，仅登记开票申请）
     */
    public static final int MAKE_INVOICE_FLAG_YES = 1;

    /**
     * 开票信息开票状态：待开票（表默认值 1），本组接口只写这个值，绝不写 2 已开票
     */
    public static final int INVOICE_STATUS_PENDING = 1;

    /**
     * 收款单单号生成器业务名称，t_serial_number.business_name 唯一键
     */
    public static final String RECEIVE_ORDER_SERIAL_BUSINESS_NAME = "应收收款单";

    /**
     * 收款单单号格式，与接口文档一致：TMS-RO-yyyyMMdd-NNN。
     * 规则写在 t_serial_number.format 里，首次使用时自动初始化该行
     */
    public static final String RECEIVE_ORDER_NUMBER_FORMAT = "TMS-RO-yyyyMMdd-[nnn]";

    /**
     * 单号周期：按日重置
     */
    public static final String SERIAL_RULE_TYPE_DAY = "day";

    /**
     * 序号占位符最小位数
     */
    public static final int SERIAL_NUMBER_MIN_WIDTH = 3;

    /**
     * 并入收款单遇到乐观锁冲突时的重试次数
     */
    public static final int MERGE_RETRY_TIMES = 1;

    /**
     * 应收费用合计下限（不含），必须大于该值才允许提交
     */
    public static final BigDecimal MIN_RECEIVE_AMOUNT = BigDecimal.ZERO;

    /**
     * 导出文件名前缀
     */
    public static final String EXPORT_FILE_PREFIX = "待提交核算运单_";

    /**
     * 导出文件名后缀
     */
    public static final String EXPORT_FILE_SUFFIX = ".xlsx";

    /**
     * 导出 Excel 页签名称
     */
    public static final String EXPORT_SHEET_NAME = "待提交核算运单";

    /**
     * 导出文件名时间格式
     */
    public static final String EXPORT_FILE_TIME_PATTERN = "yyyyMMddHHmmss";

    /**
     * 提示语：整批都已提交核算
     */
    public static final String MSG_ALL_SUBMITTED = "所选运单均已提交核算";

    /**
     * 提示语：一批运单只能属于同一货主
     */
    public static final String MSG_DIFFERENT_SHIPPER = "只能选择同一货主的运单";

    /**
     * 提示语：一批运单只能属于同一企业
     */
    public static final String MSG_DIFFERENT_ENTERPRISE = "只能选择同一企业的运单";
}