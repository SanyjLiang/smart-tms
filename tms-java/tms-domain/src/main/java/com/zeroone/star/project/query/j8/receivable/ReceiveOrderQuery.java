package com.zeroone.star.project.query.j8.receivable;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：收款单 查询条件
 * </p>
 * <p>字段名与表字段一一对应，驼峰化：account_period_date → accountPeriodDate</p>
 * <p>表：t_receive_order（主）+ t_shipper、t_waybill（关联）</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "收款单 查询条件")
public class ReceiveOrderQuery extends PageQuery {

    @Schema(description = "收款单号（模糊查询）", defaultValue = "")
    private String receiveOrderNumber;

    @Schema(description = "货主ID", defaultValue = "")
    private Long shipperId;

    @Schema(description = "货主名称（模糊查询，t_shipper.consignor）", defaultValue = "")
    private String shipperName;

    @Schema(description = "创建人ID", defaultValue = "")
    private Long createUserId;

    @Schema(description = "是否需要开票：0-不需要，1-需要", defaultValue = "")
    private Integer makeInvoiceFlag;

    @Schema(description = "对账状态", defaultValue = "")
    private Integer checkStatus;

    @Schema(description = "开票状态", defaultValue = "")
    private Integer invoiceStatus;

    @Schema(description = "核销状态", defaultValue = "")
    private Integer verificationFlag;

    @Schema(description = "账期到期日起始", type = "string", format = "date", defaultValue = "")
    private String accountPeriodDateStart;

    @Schema(description = "账期到期日截止", type = "string", format = "date", defaultValue = "")
    private String accountPeriodDateEnd;

    @Schema(description = "创建时间起始", type = "string", format = "date-time", defaultValue = "")
    private String createTimeStart;

    @Schema(description = "创建时间截止", type = "string", format = "date-time", defaultValue = "")
    private String createTimeEnd;

    @Schema(description = "业务日期起始", type = "string", format = "date", defaultValue = "")
    private String businessDateStart;

    @Schema(description = "业务日期截止", type = "string", format = "date", defaultValue = "")
    private String businessDateEnd;

    @Schema(description = "运单号（模糊查询，t_waybill.waybill_number）", defaultValue = "")
    private String waybillNumber;

    @Schema(description = "销售ID（t_shipper.manager_id）", defaultValue = "")
    private Long managerId;

    @Schema(description = "客服ID（t_shipper.customer_service_id）", defaultValue = "")
    private Long customerServiceId;

    @Schema(description = "是否逾期：0-否，1-是（按账期到期日与当天比较）", defaultValue = "")
    private Integer overdueFlag;

    @Schema(description = "关键字（模糊匹配 收款单号 / 创建人 / 运单号，核销列表页面搜索框）", defaultValue = "")
    private String keywords;
}
