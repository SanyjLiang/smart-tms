package com.zeroone.star.project.vo.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;

/**
 * 运单费用详情。
 * 用于列表页和详情页共用的费用弹窗。
 */
@Data
@Schema(description = "运单费用详细")
public class WaybillFeeDetailVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "运单ID", example = "1001")
    private Long waybillId;

    @Schema(description = "订单ID", example = "2001")
    private Long orderId;

    @Schema(description = "运单号", example = "TYD202603280038")
    private String waybillNumber;

    @Schema(description = "订单号", example = "TDD202603280016")
    private String orderNo;

    @Schema(description = "货主名称", example = "速运科技")
    private String shipperName;

    @Schema(description = "创建人", example = "智运")
    private String createUserName;

    @Schema(description = "车队名称")
    private String fleetName;

    @Schema(description = "司机姓名", example = "成昆")
    private String driverName;

    @Schema(description = "车辆号牌", example = "豫CN478S")
    private String vehicleNumber;

    @Schema(description = "箱号")
    private String containerNumber;

    @Schema(description = "铅封号")
    private String leadSealNumber;

    @Schema(description = "创建时间", example = "2026-03-28 02:34:07")
    private LocalDateTime createTime;

    @Schema(description = "备注")
    private String remark;

    @Schema(description = "订单类型编码")
    private Integer orderType;

    @Schema(description = "结算类型编码：10-司机，20-车队", example = "10")
    private Integer settleType;

    @Schema(description = "是否分段运输")
    private Boolean splitTransportFlag;

    @Schema(description = "是否已提交应付结算")
    private Boolean submitPayFlag;

    @Schema(description = "是否已提交应收核算")
    private Boolean submitReceiveFlag;

    @Schema(description = "网络货运费率")
    private BigDecimal nftRate;

    @Schema(description = "网络货运企业名称")
    private String nftEnterpriseName;

    @Schema(description = "应付费用明细")
    private List<WaybillPayableCostVO> costList;

    @Schema(description = "应收费用明细")
    private List<WaybillReceiveCostVO> receiveCostList;
}
