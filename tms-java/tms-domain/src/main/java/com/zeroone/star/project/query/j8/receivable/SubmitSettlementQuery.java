package com.zeroone.star.project.query.j8.receivable;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：提交核算 查询条件
 * </p>
 * <p>字段名与表字段一一对应，驼峰化：submit_receive_flag → submitReceiveFlag</p>
 * <p>表：t_waybill（主）+ t_shipper（关联）</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author wumeng
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "提交核算 查询条件")
public class SubmitSettlementQuery extends PageQuery {

    @Schema(description = "运单号（模糊查询）", defaultValue = "")
    private String waybillNumber;

    @Schema(description = "货主ID", defaultValue = "")
    private Long shipperId;

    @Schema(description = "货主名称（模糊查询，t_shipper.consignor）", defaultValue = "")
    private String shipperName;

    @Schema(description = "提交状态：0-未提交，1-已提交", defaultValue = "")
    private Integer submitReceiveFlag;

    @Schema(description = "业务日期起始", type = "string", format = "date", defaultValue = "")
    private String businessDateStart;

    @Schema(description = "业务日期截止", type = "string", format = "date", defaultValue = "")
    private String businessDateEnd;
}
