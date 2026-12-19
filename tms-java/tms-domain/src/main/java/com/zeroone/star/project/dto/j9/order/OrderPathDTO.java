package com.zeroone.star.project.dto.j9.order;

import com.zeroone.star.project.support.j9.order.IntegerValues;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.Size;
import jakarta.validation.constraints.Digits;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.DecimalMax;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>描述：订单运输路线明细（字段对齐 t_order_path 表）</p>
 * <p>版权：&copy;01星球</p>
 *
 * @author jager
 * @version 1.0.0
 */
@Data
@Schema(description = "订单运输路线明细")
public class OrderPathDTO {

    @Schema(description = "路线明细ID（新增时为空）", example = "6001")
    private Long orderPathId;

    @Schema(description = "类型(1-提箱 2-装货 3-卸货 4-还箱)", example = "2", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "路线类型不能为空")
    @IntegerValues(value = {1, 2, 3, 4}, message = "type取值不合法")
    private Integer type;

    @Schema(description = "省份编码", example = "310000")
    @NotBlank(message = "province不能为空")
    @Size(max = 100, message = "province最多100个字符")
    private String province;

    @Schema(description = "省份名称", example = "上海市")
    @NotBlank(message = "provinceName不能为空")
    @Size(max = 100, message = "provinceName最多100个字符")
    private String provinceName;

    @Schema(description = "城市编码", example = "310115")
    @NotBlank(message = "city不能为空")
    @Size(max = 100, message = "city最多100个字符")
    private String city;

    @Schema(description = "城市名称", example = "浦东新区")
    @NotBlank(message = "cityName不能为空")
    @Size(max = 100, message = "cityName最多100个字符")
    private String cityName;

    @Schema(description = "区县编码", example = "310115")
    @Size(max = 100, message = "district长度超过限制")
    private String district;

    @Schema(description = "区县名称", example = "浦东新区")
    @Size(max = 100, message = "districtName长度超过限制")
    private String districtName;

    @Schema(description = "详细地址", example = "XX路100号")
    @Size(max = 255, message = "address长度超过限制")
    private String address;

    @Schema(description = "联系人", example = "李四")
    @Size(max = 100, message = "contactName长度超过限制")
    private String contactName;

    @Schema(description = "联系电话", example = "13800138000")
    @Size(max = 100, message = "contactPhone长度超过限制")
    private String contactPhone;

    @Schema(description = "经度", example = "121.473701")
    @DecimalMin(value = "-180", message = "longitude超出范围")
    @DecimalMax(value = "180", message = "longitude超出范围")
    @Digits(integer = 3, fraction = 6, message = "longitude最多6位小数")
    private BigDecimal longitude;

    @Schema(description = "纬度", example = "31.230416")
    @DecimalMin(value = "-90", message = "latitude超出范围")
    @DecimalMax(value = "90", message = "latitude超出范围")
    @Digits(integer = 2, fraction = 6, message = "latitude最多6位小数")
    private BigDecimal latitude;
}
