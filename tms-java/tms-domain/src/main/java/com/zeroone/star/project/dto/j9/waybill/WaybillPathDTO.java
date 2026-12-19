package com.zeroone.star.project.dto.j9.waybill;

import com.fasterxml.jackson.databind.annotation.JsonDeserialize;
import com.zeroone.star.project.support.j9.waybill.StrictIntegerDeserializer;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.DecimalMax;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.Digits;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.math.BigDecimal;

/**
 * 运单路线地点数据，对应t_waybill_path。
 */
@Data
@Schema(description = "运单路线地点，字段与t_waybill_path对应")
public class WaybillPathDTO {

    @Schema(description = "路线地点类型：1-提箱，2-装货，3-卸货，4-还箱",
            example = "2", defaultValue = "2", allowableValues = {"1", "2", "3", "4"},
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "路线地点类型不能为空")
    @Min(value = 1, message = "路线地点类型只能为1提箱、2装货、3卸货、4还箱")
    @Max(value = 4, message = "路线地点类型只能为1提箱、2装货、3卸货、4还箱")
    @JsonDeserialize(using = StrictIntegerDeserializer.class)
    private Integer type;

    @Schema(description = "省份编码", example = "410000", defaultValue = "410000", maxLength = 100,
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "省份编码不能为空")
    @Size(max = 100)
    private String province;

    @Schema(description = "省份名称", example = "河南省", defaultValue = "河南省", maxLength = 100,
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "省份名称不能为空")
    @Size(max = 100)
    private String provinceName;

    @Schema(description = "城市编码", example = "410100", defaultValue = "410100", maxLength = 100,
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "城市编码不能为空")
    @Size(max = 100)
    private String city;

    @Schema(description = "城市名称", example = "郑州市", defaultValue = "郑州市", maxLength = 100,
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "城市名称不能为空")
    @Size(max = 100)
    private String cityName;

    @Schema(description = "区县编码", example = "410102", defaultValue = "410102", maxLength = 100)
    @Size(max = 100)
    private String district;

    @Schema(description = "区县名称", example = "中原区", defaultValue = "中原区", maxLength = 100)
    @Size(max = 100)
    private String districtName;

    @Schema(description = "详细地址", example = "中原路1号", defaultValue = "中原路1号", maxLength = 255)
    @Size(max = 255)
    private String address;

    @Schema(description = "联系人", example = "张三", defaultValue = "张三", maxLength = 100)
    @Size(max = 100)
    private String contactName;

    @Schema(description = "联系电话", example = "13800138000", defaultValue = "13800138000", maxLength = 100)
    @Size(max = 100)
    private String contactPhone;

    @Schema(description = "经度，范围-180至180，最多6位小数", example = "113.625368",
            defaultValue = "113.625368", minimum = "-180", maximum = "180")
    @DecimalMin(value = "-180", message = "经度不能小于-180")
    @DecimalMax(value = "180", message = "经度不能大于180")
    @Digits(integer = 3, fraction = 6, message = "经度最多6位小数")
    private BigDecimal longitude;

    @Schema(description = "纬度，范围-90至90，最多6位小数", example = "34.746599",
            defaultValue = "34.746599", minimum = "-90", maximum = "90")
    @DecimalMin(value = "-90", message = "纬度不能小于-90")
    @DecimalMax(value = "90", message = "纬度不能大于90")
    @Digits(integer = 2, fraction = 6, message = "纬度最多6位小数")
    private BigDecimal latitude;
}
