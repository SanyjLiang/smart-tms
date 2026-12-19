package com.zeroone.star.project.vo.j9.order;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;
import lombok.Data;

/**
 * 订单完整详情。
 *
 * @author j9
 */
@Data
@Schema(description = "订单完整详情")
public class OrderDetailVO {

    /** 订单ID。 */
    @Schema(description = "订单ID", example = "190001")
    private Long orderId;

    /** 订单编号。 */
    @Schema(description = "订单编号", example = "TDD202611200001")
    private String orderNo;

    /** 货主ID。 */
    @Schema(description = "货主ID", example = "1001")
    private Long shipperId;

    /** 调度员ID。 */
    @Schema(description = "调度员ID", example = "1001")
    private Long scheduleId;

    /** 销售ID。 */
    @Schema(description = "销售ID", example = "1001")
    private Long managerId;

    /** 货主全称。 */
    @Schema(description = "货主全称", example = "易运科技有限公司")
    private String consignor;

    /** 货主简称。 */
    @Schema(description = "货主简称", example = "易运科技")
    private String shortName;

    /** 调度员名称。 */
    @Schema(description = "调度员名称", example = "张三")
    private String scheduleName;

    /** 销售名称。 */
    @Schema(description = "销售名称", example = "李四")
    private String managerName;

    /** 所属区域名称。 */
    @Schema(description = "所属区域名称", example = "华中")
    private String areaDesc;

    /** 业务类型名称。 */
    @Schema(description = "业务类型名称", example = "订舱")
    private String containerBusinessTypeName;

    /** 柜型名称。 */
    @Schema(description = "柜型名称", example = "40HQ")
    private String cabinetName;

    /** 创建人。 */
    @Schema(description = "创建人", example = "张三")
    private String createUserName;

    /** 订单状态：50-运输中，60-已完成，70-已取消。 */
    @Schema(description = "订单状态：50-运输中，60-已完成，70-已取消", example = "50", allowableValues = {"50", "60", "70"})
    private Integer status;

    /** 运输类型：1002998-集装箱运输，1002996-普货运输。 */
    @Schema(description = "运输类型：1002998-集装箱运输，1002996-普货运输", example = "1002998", allowableValues = {"1002998", "1002996"})
    private Integer businessTypeCode;

    /** 订单类型：1-普通订单，2-网络货运。 */
    @Schema(description = "订单类型：1-普通订单，2-网络货运", example = "1", allowableValues = {"1", "2"})
    private Integer orderType;

    /** 是否分段运输。 */
    @Schema(description = "是否分段运输", example = "false")
    private Boolean splitTransportFlag;

    /** 是否分配运单。 */
    @Schema(description = "是否分配运单", example = "false")
    private Boolean scheduleFlag;

    /** 装货时间。 */
    @Schema(description = "装货时间", example = "2026-11-20 09:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime loadTime;

    /** 卸货时间。 */
    @Schema(description = "卸货时间", example = "2026-11-20 09:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime unloadTime;

    /** 最迟提箱时间。 */
    @Schema(description = "最迟提箱时间", example = "2026-11-20 09:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime latestPackingTime;

    /** 创建时间。 */
    @Schema(description = "创建时间", example = "2026-11-20 09:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;

    /** 提箱地点摘要。 */
    @Schema(description = "提箱地点摘要", example = "郑州物流园")
    private String containerLocation;

    /** 装货地点摘要。 */
    @Schema(description = "装货地点摘要", example = "郑州物流园")
    private String placingLocation;

    /** 卸货地点摘要。 */
    @Schema(description = "卸货地点摘要", example = "郑州物流园")
    private String unloadingLocation;

    /** 还箱地点摘要。 */
    @Schema(description = "还箱地点摘要", example = "郑州物流园")
    private String returnContainerLocation;

    /** 货物信息及总量、剩余量。 */
    @Schema(description = "货物信息及总量、剩余量")
    private List<OrderGoodsVO> goodsList;

    /** 业务类型ID，集装箱运输时填写。 */
    @Schema(description = "业务类型ID，集装箱运输时填写", example = "1003")
    private Long containerBusinessTypeId;

    /** 柜型ID，集装箱运输时填写。 */
    @Schema(description = "柜型ID，集装箱运输时填写", example = "1004")
    private Long cabinetId;

    /** 网络货运平台企业ID，网络订单时填写。 */
    @Schema(description = "网络货运平台企业ID，网络订单时填写", example = "1005")
    private Long nftEnterpriseId;

    /** 所属区域字典编码。 */
    @Schema(description = "所属区域字典编码", example = "AREA_001")
    private String areaId;

    /** 运输距离，单位公里；按当前数据库使用整数。 */
    @Schema(description = "运输距离，单位公里；按当前数据库使用整数", example = "320")
    private Long distance;

    /** 税点，单位百分比，最多两位小数。 */
    @Schema(description = "税点，单位百分比，最多两位小数", example = "9.50")
    private BigDecimal taxPoint;

    /** 客户联系人。 */
    @Schema(description = "客户联系人", example = "李四")
    private String shipperContact;

    /** 客户订单号。 */
    @Schema(description = "客户订单号", example = "KH202611200001")
    private String shipperOrderNumber;

    /** 单趟应收运价，单位元。 */
    @Schema(description = "单趟应收运价，单位元", example = "3600.0000")
    private BigDecimal singleTripReceiveAmount;

    /** 单趟应付运价，单位元。 */
    @Schema(description = "单趟应付运价，单位元", example = "2800.0000")
    private BigDecimal singleTripFreightAmount;

    /** 订单备注。 */
    @Schema(description = "订单备注", example = "按时送达")
    private String remark;

    /** 所选基础运输路线ID；具体地点以pathList为准。 */
    @Schema(description = "所选基础运输路线ID；具体地点以pathList为准", example = "1006")
    private Long transportRouteId;

    /** 订单所属企业ID，由登录上下文确定。 */
    @Schema(description = "订单所属企业ID，由登录上下文确定", example = "100")
    private Long enterpriseId;

    /** 订单所属企业名称。 */
    @Schema(description = "订单所属企业名称", example = "零壹物流")
    private String enterpriseName;

    /** 运输路线名称。 */
    @Schema(description = "运输路线名称", example = "郑州—西安")
    private String transportRouteName;

    /** 路线地点信息。 */
    @Schema(description = "路线地点信息")
    private List<OrderPathVO> pathList;
}
