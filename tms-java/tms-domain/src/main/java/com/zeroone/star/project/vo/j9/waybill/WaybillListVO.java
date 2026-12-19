package com.zeroone.star.project.vo.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

/** 运单列表中展示的一条记录。 */
@Data
@Schema(description = "运单列表项")
public class WaybillListVO {

    @Schema(description = "运单ID，列表行标识及详情/操作请求使用")
    private Long waybillId;

    @Schema(description = "订单ID，跳转订单详情使用")
    private Long orderId;

    @Schema(description = "货主ID")
    private Long shipperId;

    @Schema(description = "运单号", example = "TYD202603280038")
    private String waybillNumber;

    @Schema(description = "订单号", example = "TDD202603280016")
    private String orderNo;

    @Schema(description = "业务时间", example = "2026-03-01")
    private LocalDate businessDate;

    @Schema(description = "货主", example = "速运科技")
    private String shortName;

    @Schema(description = "司机", example = "成昆")
    private String driverName;

    @Schema(description = "车辆", example = "豫CN478S")
    private String vehicleNumber;

    @Schema(description = "车队")
    private String fleetName;

    @Schema(description = "运单状态编码：10待接单、20运输中、30运输完成、50作废", example = "20")
    private Integer waybillStatus;

    @Schema(description = "运单状态文字，供展示")
    private String waybillStatusName;

    @Schema(description = "审核状态编码")
    private Integer auditStatus;

    @Schema(description = "箱号")
    private String containerNumber;

    @Schema(description = "铅封号")
    private String leadSealNumber;

    @Schema(description = "柜型", example = "40HC")
    private String cabinetName;

    @Schema(description = "结算方式", example = "到付")
    private Integer settleMode;

    @Schema(description = "运输方式", example = "长途")
    private Integer transportMode;

    @Schema(description = "应付现金", example = "8000.0000")
    private BigDecimal payableCashAmount;

    @Schema(description = "应付油卡", example = "300.0000")
    private BigDecimal payableOilCardAmount;

    @Schema(description = "合计应付", example = "8000.0000")
    private BigDecimal payableAmount;

    @Schema(description = "合计应收", example = "9500.0000")
    private BigDecimal receiveAmount;

    @Schema(description = "税点", example = "9.0000")
    private BigDecimal taxPoint;

    @Schema(description = "税金", example = "784.6100")
    private BigDecimal taxAmount;

    @Schema(description = "司机工资", example = "0.0000")
    private BigDecimal salaryAmount;


    @Schema(description = "在途费用，前端列表字段名")
    private BigDecimal carCostAmount;

    @Schema(description = "利润", example = "715.6000")
    private BigDecimal profitAmount;

    @Schema(description = "装货磅重", example = "10.500")
    private BigDecimal loadPoundListQuantity;


    @Schema(description = "卸货磅重", example = "10.300")
    private BigDecimal unloadPoundListQuantity;


    @Schema(description = "回单")
    private List<WaybillAttachmentVO> receiptAttachment;

    @Schema(description = "合同附件列表")
    private List<WaybillAttachmentVO> contractFile;

    @Schema(description = "装箱地点", example = "河南省洛阳市新安县华山路")
    private String containerLoadingAddress;

    @Schema(description = "装货地点", example = "河南省洛阳市嵩县")
    private String loadingAddress;

    @Schema(description = "卸货地点", example = "北京市北京城区昌平区")
    private String unloadingAddress;

    @Schema(description = "还箱地点", example = "北京市北京城区昌平区")
    private String containerReturnAddress;

    @Schema(description = "提箱地点，前端列表字段名")
    private String containerLocation;

    @Schema(description = "装货地点，前端列表字段名")
    private String placingLocation;

    @Schema(description = "还箱地点，前端列表字段名")
    private String returnContainerLocation;

    @Schema(description = "调度", example = "智运")
    private String dispatcherName;

    @Schema(description = "销售", example = "智运")
    private String salespersonName;

    @Schema(description = "销售名称，前端列表字段名")
    private String orderManagerName;

    @Schema(description = "客服", example = "1024lab")
    private String customerServiceName;

    @Schema(description = "创建人", example = "1024lab")
    private String creatorName;

    @Schema(description = "创建人名称，前端列表字段名")
    private String createUserName;

    @Schema(description = "调度名称")
    private String scheduleName;

    @Schema(description = "订单创建人名称")
    private String orderCreateUserName;

    @Schema(description = "收款单号列表")
    private List<String> receiveOrderNumberList;

    @Schema(description = "是否已提交应付结算")
    private Boolean submitPayFlag;

    @Schema(description = "是否已提交应收结算")
    private Boolean submitReceiveFlag;

    @Schema(description = "是否已确认收款")
    private Boolean confirmReceiveFlag;

    @Schema(description = "是否分段运输")
    private Boolean splitTransportFlag;

    @Schema(description = "创建时间", example = "2026-03-28 02:34:07")
    private LocalDateTime createTime;

}
