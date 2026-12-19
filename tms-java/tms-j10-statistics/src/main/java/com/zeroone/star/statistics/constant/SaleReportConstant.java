package com.zeroone.star.statistics.constant;

/**
 * <p>
 * 描述：销售报表相关常量
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
public final class SaleReportConstant {

    private SaleReportConstant() {
    }

    /**
     * 销售角色编码默认值，实际优先从 t_system_config 中读取 sales_role_code
     */
    public static final String DEFAULT_SALES_ROLE_CODE = "sales_role";

    /**
     * 销售角色编码系统配置键
     */
    public static final String SALES_ROLE_CODE_CONFIG_KEY = "sales_role_code";

    /**
     * 金额保留小数位
     */
    public static final int AMOUNT_SCALE = 2;

    /**
     * 差异金额保留小数位
     */
    public static final int DETAIL_SCALE = 4;

    /**
     * 百分比保留小数位
     */
    public static final int RATE_SCALE = 2;

    /**
     * 销售日报表导出文件名
     */
    public static final String SALE_DAY_FILE_NAME = "销售日报表";

    /**
     * 销售收入成本明细表导出文件名
     */
    public static final String SALE_AMOUNT_FILE_NAME = "销售收入成本明细表";

    /**
     * 部门合计行后缀
     */
    public static final String DEPARTMENT_TOTAL_SUFFIX = "_合计";

    /**
     * 部门合计序号
     */
    public static final String DEPARTMENT_TOTAL_SERIAL_NO = "部门合计";
}
