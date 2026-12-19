package com.zeroone.star.project.vo.j10.statistics;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 运单利润查询展示结果（同时承载列表末尾的“合计”行，此时 {@code shortName} 为“合计”）。
 *
 * @author RecursiveEcho
 * @time 11/18 19:03:01
 */
@Data
@Schema (description = "运单利润查询结果")
public class WaybillProfitVO {

  @Schema (description = "运单ID")
  private Long waybillId;

  @Schema (description = "运单号")
  private String waybillNumber;

  @Schema (description = "货主简称")
  private String shortName;

  @Schema (description = "利润金额")
  private BigDecimal profitAmount;

  @Schema(description = "税额")
  private BigDecimal taxAmount;

  @Schema(description = "应收金额")
  private BigDecimal receiveAmount;

  @Schema(description = "应付金额")
  private BigDecimal payableAmount;

  @Schema(description = "司机工资")
  private BigDecimal salaryAmount;

  @Schema(description = "在途费用")
  private BigDecimal carCostAmount;

  @Schema(description = "订单ID")
  private Long orderId;

  @Schema(description = "订单号")
  private String orderNo;

  @Schema(description = "订单备注")
  private String orderRemark;

  @Schema(description = "业务类型")
  private String containerBusinessTypeName;

  @Schema(description = "应收单号")
  private String receiveOrderNumber;

  @Schema(description = "所属公司名称")
  private String enterpriseName;

  @Schema(description = "箱号")
  private String containerNumber;

  @Schema(description = "铅封号")
  private String leadSealNumber;

  @Schema(description = "柜型名称")
  private String cabinetName;

  @Schema(description = "结算方式")
  private Integer settleMode;

  @Schema(description = "结算类型")
  private Integer settleType;

  @Schema(description = "司机名称")
  private String driverName;

  @Schema(description = "车牌号")
  private String vehicleNumber;

  @Schema(description = "发货时间")
  private LocalDateTime deliverGoodsTime;

  @Schema(description = "收货时间")
  private LocalDateTime receiveGoodsTime;

  @Schema(description = "装货时间")
  private LocalDateTime loadTime;

  @Schema(description = "卸货时间")
  private LocalDateTime unloadTime;

  @Schema(description = "重量（kg）")
  private BigDecimal totalWeight;

  @Schema(description = "提箱地点和相关联系人")
  private String containerLocation;

  @Schema(description = "装货地点和相关联系人")
  private String placingLocation;

  @Schema(description = "卸货地点和相关联系人")
  private String unloadingLocation;

  @Schema(description = "还箱地点和相关联系人")
  private String returnContainerLocation;

  @Schema(description = "合同编号")
  private String contractCode;

  @Schema(description = "创建人名称")
  private String createUserName;

  @Schema(description = "货主业务负责人名称")
  private String shipperManagerName;

  @Schema(description = "客服（订单创建人名称）")
  private String orderCreateUserName;

  @Schema(description = "创建时间")
  private LocalDateTime createTime;

  @Schema(description = "订单调度")
  private String scheduleName;

  @Schema(description = "业务时间")
  private LocalDate businessDate;

  @Schema(description = "应付费用明细（动态列，按costItemId区分：现金、油卡、过磅费、压夜费、超重费、提箱费、还箱费、报关费、绕园费、放空费、修箱费、服务费、其他费）")
  private List<WaybillProfitCostVO> costList;

  @Schema(description = "应收费用明细（动态列，按costItemId区分：运费、油卡、过磅费、压夜费、超重费、提箱费、还箱费、报关费、绕园费、放空费、修箱费、服务费、其他费）")
  private List<WaybillProfitReceiveCostVO> receiveCostList;

  @Schema(description = "付款状态")
  private Integer payStatus;

  @Schema(description = "运输方式")
  private Integer transportMode;
}
