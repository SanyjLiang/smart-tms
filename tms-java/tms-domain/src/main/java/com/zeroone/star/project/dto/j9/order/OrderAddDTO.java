package com.zeroone.star.project.dto.j9.order;

import com.fasterxml.jackson.annotation.JsonIgnore;
import jakarta.validation.constraints.AssertTrue;
import com.zeroone.star.project.support.j9.order.IntegerValues;
import com.fasterxml.jackson.annotation.JsonFormat;
import com.fasterxml.jackson.databind.annotation.JsonDeserialize;
import com.zeroone.star.project.support.j9.order.OrderDateTimeDeserializer;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.Digits;
import jakarta.validation.constraints.DecimalMax;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.PositiveOrZero;
import jakarta.validation.constraints.Size;
import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;
import lombok.Data;

/**
 * 新增订单请求。
 *
 * @author j9
 */
@Data
@Schema(description = "新增订单请求")
public class OrderAddDTO {

    /** 货主ID。 */
    @Schema(description = "货主ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "货主不能为空")
    @Positive
    private Long shipperId;

    /** 本单调度员ID。 */
    @Schema(description = "本单调度员ID", example = "1002", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "调度员不能为空")
    @Positive
    private Long scheduleId;

    /** 运输类型：1002998-集装箱运输，1002996-普货运输；集装箱运输时填写业务类型和柜型。 */
    @Schema(description = "运输类型：1002998-集装箱运输，1002996-普货运输；集装箱运输时填写业务类型和柜型", example = "1002998", type = "integer", allowableValues = {"1002998", "1002996"}, requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "运输类型不能为空")
    @IntegerValues(value = {1002998, 1002996}, message = "businessTypeCode取值不合法")
    private Integer businessTypeCode;

    /** 业务类型ID，集装箱运输时填写。 */
    @Schema(description = "业务类型ID，集装箱运输时填写", example = "1003")
    @Positive
    private Long containerBusinessTypeId;

    /** 柜型ID，集装箱运输时填写。 */
    @Schema(description = "柜型ID，集装箱运输时填写", example = "1004")
    @Positive
    private Long cabinetId;

    /** 订单类型：1-普通订单，2-网络货运；默认1。 */
    @Schema(description = "订单类型：1-普通订单，2-网络货运；默认1", example = "1", type = "integer", allowableValues = {"1", "2"}, defaultValue = "1")
    @IntegerValues(value = {1, 2}, message = "orderType取值不合法")
    private Integer orderType = 1;

    /** 网络货运平台企业ID，网络订单时填写。 */
    @Schema(description = "网络货运平台企业ID，网络订单时填写", example = "1005")
    @Positive
    private Long nftEnterpriseId;

    /** 是否分段运输，默认false。 */
    @Schema(description = "是否分段运输，默认false", example = "false", defaultValue = "false")
    private Boolean splitTransportFlag = false;

    /** 所属区域字典编码。 */
    @Schema(description = "所属区域字典编码", example = "AREA_001")
    @Size(max = 100)
    private String areaId;

    /** 运输距离，单位公里；按当前数据库使用整数。 */
    @Schema(description = "运输距离，单位公里；按当前数据库使用整数", example = "320")
    @PositiveOrZero
    private Long distance;

    /** 税点，单位百分比，最多两位小数。 */
    @Schema(description = "税点，单位百分比，最多两位小数", example = "9.50", defaultValue = "9.00")
    @DecimalMin("0")
    @DecimalMax("100")
    @Digits(integer = 3, fraction = 2)
    private BigDecimal taxPoint = new BigDecimal("9.00");

    /** 装货时间。 */
    @Schema(description = "装货时间", example = "2026-11-20 09:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "装卸货时间不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @JsonDeserialize(using = OrderDateTimeDeserializer.class)
    private LocalDateTime loadTime;

    /** 卸货时间。 */
    @Schema(description = "卸货时间", example = "2026-11-21 09:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "装卸货时间不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @JsonDeserialize(using = OrderDateTimeDeserializer.class)
    private LocalDateTime unloadTime;

    /** 最迟提箱时间（数据库注释为最迟装货时间）。 */
    @Schema(description = "最迟提箱时间（数据库注释为最迟装货时间）", example = "2026-11-20 08:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @JsonDeserialize(using = OrderDateTimeDeserializer.class)
    private LocalDateTime latestPackingTime;

    /** 客户联系人。 */
    @Schema(description = "客户联系人", example = "李四")
    @Size(max = 100)
    private String shipperContact;

    /** 客户订单号。 */
    @Schema(description = "客户订单号", example = "KH202611200001")
    @Size(max = 100)
    private String shipperOrderNumber;

    /** 单趟应收运价，单位元。 */
    @Schema(description = "单趟应收运价，单位元", example = "3600.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull
    @DecimalMin("0")
    @Digits(integer = 16, fraction = 4)
    private BigDecimal singleTripReceiveAmount;

    /** 单趟应付运价，单位元。 */
    @Schema(description = "单趟应付运价，单位元", example = "2800.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull
    @DecimalMin("0")
    @Digits(integer = 16, fraction = 4)
    private BigDecimal singleTripFreightAmount;

    /** 订单备注。 */
    @Schema(description = "订单备注", example = "按时送达")
    @Size(max = 200)
    private String remark;

    /** 货物信息列表。 */
    @Schema(description = "货物信息列表", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotEmpty(message = "至少填写一条货物信息")
    @Valid
    private List<@NotNull(message = "货物项不能为空") OrderGoodsDTO> goodsList;

    /** 所选基础运输路线ID；具体地点以pathList为准。 */
    @Schema(description = "所选基础运输路线ID；具体地点以pathList为准", example = "1006")
    @Positive
    private Long transportRouteId;

    /** 路线地点列表；应包括装货和卸货地点。 */
    @Schema(description = "路线地点列表；应包括装货和卸货地点", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotEmpty(message = "至少填写一条路线地点信息")
    @Valid
    private List<@NotNull(message = "地点项不能为空") OrderPathDTO> pathList;

    /** 装货时间不能晚于卸货时间。 */
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "装货时间不能晚于卸货时间")
    public boolean isLoadingTimeOrdered() {
        return loadTime == null || unloadTime == null || !loadTime.isAfter(unloadTime);
    }

    /** 集装箱运输必须填写业务类型和柜型。 */
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "集装箱运输必须填写业务类型和柜型")
    public boolean isContainerFieldsPresent() {
        return !Integer.valueOf(1002998).equals(businessTypeCode)
                || (containerBusinessTypeId != null && cabinetId != null);
    }

    /** 网络货运必须填写平台企业。 */
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "网络货运必须填写平台企业")
    public boolean isNetworkEnterprisePresent() {
        return !Integer.valueOf(2).equals(orderType) || nftEnterpriseId != null;
    }
}
