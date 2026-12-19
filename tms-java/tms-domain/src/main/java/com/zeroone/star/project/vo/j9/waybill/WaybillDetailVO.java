package com.zeroone.star.project.vo.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

/** 运单详情页的基础信息。下方可切换区块由其他VO承载 */
@Data
@Schema(description = "运单详情基础信息")
public class WaybillDetailVO {

    @Schema(description = "运单ID", example = "1")
    private Long waybillId;

    @Schema(description = "订单ID", example = "2")
    private Long orderId;

    @Schema(description = "车辆ID", example = "2")
    private Long vehicleId;

    @Schema(description = "司机ID", example = "4")
    private Long driverId;

    @Schema(description = "车队ID")
    private Long fleetId;

    @Schema(description = "车辆在途费用", example = "0")
    private BigDecimal carCostAmount;

    @Schema(description = "客户简称", example = "速运科技")
    private String shortName;

    @Schema(description = "销售", example = "智运")
    private String orderManagerName;

    @Schema(description = "订单号", example = "TDD202603280016")
    private String orderNo;

    @Schema(description = "司机联系电话", example = "18900000001")
    private String driverTelephone;

    @Schema(description = "流程实例ID")
    private Long flowInstanceId;

    @Schema(description = "装货磅单附件")
    private List<WaybillAttachmentVO> loadPoundListAttachment;

    @Schema(description = "卸货磅单附件")
    private List<WaybillAttachmentVO> unloadPoundListAttachment;

    @Schema(description = "发货时间")
    private LocalDateTime deliverGoodsTime;

    @Schema(description = "收货时间")
    private LocalDateTime receiveGoodsTime;

    @Schema(description = "运单号", example = "TYD202603280038")
    private String waybillNumber;

    @Schema(description = "运单状态编码：10待接单、20运输中、30运输完成、50作废", example = "30")
    private Integer waybillStatus;

    @Schema(description = "箱号")
    private String containerNumber;

    @Schema(description = "铅封号")
    private String leadSealNumber;

    @Schema(description = "创建人", example = "智运")
    private String createUserName;

    @Schema(description = "运输方式", example = "长途")
    private Integer transportMode;

    @Schema(description = "审核状态编码", example = "1")
    private Integer auditStatus;

    @Schema(description = "运输路线", example = "洛阳市-石家庄市")
    private String routeName;

    @Schema(description = "车队")
    private String fleetName;

    @Schema(description = "司机", example = "谢逊")
    private String driverName;

    @Schema(description = "车辆", example = "豫CN478S")
    private String vehicleNumber;

    @Schema(description = "应付现金", example = "8000.0000")
    private BigDecimal payableCashAmount;

    @Schema(description = "应付油卡", example = "0.0000")
    private BigDecimal payableOilCardAmount;

    @Schema(description = "司机工资", example = "0.0000")
    private BigDecimal salaryAmount;

    @Schema(description = "合计应付", example = "8000.0000")
    private BigDecimal payableAmount;

    @Schema(description = "合计应收", example = "9500.0000")
    private BigDecimal receiveAmount;

    @Schema(description = "税金", example = "784.4")
    private BigDecimal taxAmount;

    @Schema(description = "税点", example = "9")
    private BigDecimal taxPoint;

    @Schema(description = "利润", example = "715.6")
    private BigDecimal profitAmount;

    @Schema(description = "装货磅重", example = "10.500")
    private BigDecimal loadPoundListQuantity;

    @Schema(description = "装货时间", example = "2026-03-28 10:34:19")
    private LocalDateTime loadTime;

    @Schema(description = "卸货磅重", example = "10.300")
    private BigDecimal unloadPoundListQuantity;

    @Schema(description = "卸货时间", example = "2026-03-28 10:34:28")
    private LocalDateTime unloadTime;

    @Schema(description = "业务时间", example = "2026-03")
    private LocalDate businessDate;

    @Schema(description = "创建时间", example = "2026-03-28 02:34:07")
    private LocalDateTime createTime;

    @Schema(description = "备注")
    private String remark;

    @Schema(description = "路线地点列表")
    private List<WaybillPathVO> pathList;

    @Schema(description = "货物列表")
    private List<WaybillGoodsVO> goodsList;

    @Schema(description = "应付费用明细")
    private List<WaybillPayableCostVO> costList;

    @Schema(description = "应收费用明细")
    private List<WaybillReceiveCostVO> receiveCostList;
}
