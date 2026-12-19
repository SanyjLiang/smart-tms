package com.zeroone.star.project.dto.j9.order;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.PositiveOrZero;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>描述：修改订单入参（字段对齐 t_order 表）</p>
 * <p>版权：&copy;01星球</p>
 *
 * @author jager
 * @version 1.0.0
 */
@Data
@Schema(description = "修改订单入参")
public class OrderUpdateDTO {

    @Schema(description = "订单ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "订单ID不能为空")
    private Long orderId;

    @Schema(description = "货主(客户)ID", example = "2001")
    private Long shipperId;

    @Schema(description = "订单类型(1-普通 2-网络货运 3-安联)", example = "1")
    private Integer orderType;

    @Schema(description = "是否分段运输", example = "false")
    private Boolean splitTransportFlag;

    @Schema(description = "推单企业ID", example = "3001")
    private Long nftEnterpriseId;

    @Schema(description = "调度员ID", example = "3001")
    private Long scheduleId;

    @Schema(description = "所属区域(字典)", example = "310000")
    @Size(max = 100, message = "所属区域不能超过100个字符")
    private String areaId;

    @Schema(description = "运输类型编码(字典: 1002996 / 1002998)", example = "1002996")
    private Integer businessTypeCode;

    @Schema(description = "业务类型ID", example = "8001")
    private Long containerBusinessTypeId;

    @Schema(description = "柜型ID", example = "9001")
    private Long cabinetId;

    @Schema(description = "运输距离(公里)", example = "120")
    @PositiveOrZero
    private Long distance;

    @Schema(description = "提箱地点", example = "上海港")
    @Size(max = 100, message = "提箱地点不能超过100个字符")
    private String containerLocation;

    @Schema(description = "装货地点", example = "上海市浦东新区XX路")
    @Size(max = 100, message = "装货地点不能超过100个字符")
    private String placingLocation;

    @Schema(description = "卸货地点", example = "杭州市余杭区XX路")
    @Size(max = 100, message = "卸货地点不能超过100个字符")
    private String unloadingLocation;

    @Schema(description = "还箱地点", example = "杭州港")
    @Size(max = 100, message = "还箱地点不能超过100个字符")
    private String returnContainerLocation;

    @Schema(description = "运输路线ID", example = "7001")
    private Long transportRouteId;

    @Schema(description = "运输路线名称", example = "上海-杭州")
    private String transportRouteName;

    @Schema(description = "单趟应收金额", example = "5000.0000")
    @PositiveOrZero
    private BigDecimal singleTripReceiveAmount;

    @Schema(description = "单趟应付金额", example = "4200.0000")
    @PositiveOrZero
    private BigDecimal singleTripFreightAmount;

    @Schema(description = "税点", example = "9")
    @PositiveOrZero
    private Integer taxPoint;

    @Schema(description = "装货时间", example = "2026-11-22T08:00:00")
    private LocalDateTime loadTime;

    @Schema(description = "卸货时间", example = "2026-11-22T18:00:00")
    private LocalDateTime unloadTime;

    @Schema(description = "最迟装货时间", example = "2026-11-22T07:00:00")
    private LocalDateTime latestPackingTime;

    @Schema(description = "备注", example = "加急")
    private String remark;

    @Schema(description = "客户联系人", example = "张三")
    @Size(max = 100, message = "客户联系人不能超过100个字符")
    private String shipperContact;

    @Schema(description = "客户订单号", example = "PO20261122")
    @Size(max = 100, message = "客户订单号不能超过100个字符")
    private String shipperOrderNumber;

    @Schema(description = "业务负责人ID", example = "3002")
    private Long managerId;

    @Schema(description = "运输路线明细")
    @Valid
    private List<OrderPathDTO> pathList;

    @Schema(description = "货物明细")
    @Valid
    private List<OrderGoodsItemDTO> goodsList;
}