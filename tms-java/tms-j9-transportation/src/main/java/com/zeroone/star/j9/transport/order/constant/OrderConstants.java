package com.zeroone.star.j9.transport.order.constant;

import java.util.Map;

/**
 * <p>描述：订单模块业务常量</p>
 * <p>版权：&copy;01星球</p>
 *
 * <p>状态、运输类型取自需求文档的代码枚举；操作记录取值沿用参考系统
 * （business_type=7 订单，operate_type=1 保存 / 2 更新，operator_type=1 员工）。</p>
 *
 * @author j9
 * @version 1.0.0
 */
public final class OrderConstants {

    private OrderConstants() {
    }

    /** 订单状态：运输中。 */
    public static final int STATUS_TRANSPORTING = 50;

    /** 订单状态：已完成。 */
    public static final int STATUS_COMPLETED = 60;

    /** 订单状态：已取消。 */
    public static final int STATUS_CANCELLED = 70;

    /** 运输类型：集装箱运输。 */
    public static final int BUSINESS_TYPE_CONTAINER = 1002998;

    /** 运输类型：普货运输。 */
    public static final int BUSINESS_TYPE_NORMAL = 1002996;

    /** 订单类型：普通订单（表默认值是 0，业务约定写入 1）。 */
    public static final int ORDER_TYPE_NORMAL = 1;

    /** 运单状态：作废，不参与改货主级联。 */
    public static final int WAYBILL_STATUS_CANCELLED = 50;

    /** 批量改货主单次上限。 */
    public static final int MAX_BATCH_ORDER = 100;

    /** 单次导入行数上限。 */
    public static final int MAX_IMPORT_ROWS = 5000;

    /** 订单号生成器在 t_serial_number 中的业务名称。 */
    public static final String SERIAL_BUSINESS_NAME = "订单号";
    /** 运单号生成器在 t_serial_number 中的业务名称。 */
    public static final String SERIAL_BUSINESS_NAME_WAYBILL = "运单号";

    /** 操作记录：单据类型=订单。 */
    public static final int TRACER_BUSINESS_ORDER = 7;

    /** 操作记录：单据类型描述。 */
    public static final String TRACER_BUSINESS_ORDER_DESC = "订单";

    /** 操作记录：保存。 */
    public static final int TRACER_OPERATE_SAVE = 1;

    /** 操作记录：更新。 */
    public static final int TRACER_OPERATE_UPDATE = 2;

    /** 操作记录：操作人类型=员工。 */
    public static final int TRACER_OPERATOR_EMPLOYEE = 1;

    /** 操作记录：操作人类型描述。 */
    public static final String TRACER_OPERATOR_EMPLOYEE_DESC = "员工";

    /** 订单状态名称到代码的映射，导入时使用。 */
    public static final Map<String, Integer> STATUS_NAME_MAP = Map.of(
            "运输中", STATUS_TRANSPORTING,
            "已完成", STATUS_COMPLETED,
            "已取消", STATUS_CANCELLED);

    /** 运输类型名称到代码的映射，导入时使用。 */
    public static final Map<String, Integer> BUSINESS_TYPE_NAME_MAP = Map.of(
            "集装箱运输", BUSINESS_TYPE_CONTAINER,
            "集装箱", BUSINESS_TYPE_CONTAINER,
            "普货运输", BUSINESS_TYPE_NORMAL,
            "普货", BUSINESS_TYPE_NORMAL);

    /**
     * 订单状态代码转导出展示名称。
     *
     * @param status 状态代码
     * @return 展示名称，未知代码原样返回
     */
    public static String statusName(Integer status) {
        if (status == null) {
            return "";
        }
        return switch (status) {
            case STATUS_TRANSPORTING -> "运输中";
            case STATUS_COMPLETED -> "已完成";
            case STATUS_CANCELLED -> "已取消";
            default -> String.valueOf(status);
        };
    }

    /**
     * 运输类型代码转导出展示名称。
     *
     * @param businessTypeCode 运输类型代码
     * @return 展示名称，未知代码原样返回
     */
    public static String businessTypeName(Integer businessTypeCode) {
        if (businessTypeCode == null) {
            return "";
        }
        return switch (businessTypeCode) {
            case BUSINESS_TYPE_CONTAINER -> "集装箱运输";
            case BUSINESS_TYPE_NORMAL -> "普货运输";
            default -> String.valueOf(businessTypeCode);
        };
    }
}
