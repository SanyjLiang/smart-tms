package com.zeroone.star.project.dto.j3.yard;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;
import java.io.Serializable;

/**
 * <p>
 * 描述：堆场数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "堆场数据对象")
public class YardDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @NotNull(message = "堆场ID不能为空")
    @Positive(message = "堆场ID必须大于0")
    @Schema(description = "堆场ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long yardId;

    @NotBlank(message = "堆场名称不能为空")
    @Size(max = 255, message = "堆场名称长度不能超过255")
    @Schema(description = "堆场名称", example = "上海洋山堆场", requiredMode = Schema.RequiredMode.REQUIRED)
    private String yardName;

    @NotBlank(message = "堆场编号不能为空")
    @Size(max = 255, message = "堆场编号长度不能超过255")
    @Schema(description = "堆场编号", example = "YARD-SH-01", requiredMode = Schema.RequiredMode.REQUIRED)
    private String yardCode;

    @NotBlank(message = "省份不能为空")
    @Size(max = 100, message = "省份长度不能超过100")
    @Schema(description = "省份编码", example = "310000", requiredMode = Schema.RequiredMode.REQUIRED)
    private String province;

    @NotBlank(message = "省份名称不能为空")
    @Size(max = 100, message = "省份名称长度不能超过100")
    @Schema(description = "省份名称", example = "上海市", requiredMode = Schema.RequiredMode.REQUIRED)
    private String provinceName;

    @NotBlank(message = "市不能为空")
    @Size(max = 100, message = "市长度不能超过100")
    @Schema(description = "城市编码", example = "310100", requiredMode = Schema.RequiredMode.REQUIRED)
    private String city;

    @NotBlank(message = "城市名称不能为空")
    @Size(max = 100, message = "城市名称长度不能超过100")
    @Schema(description = "城市名称", example = "上海市", requiredMode = Schema.RequiredMode.REQUIRED)
    private String cityName;

    @NotBlank(message = "区县不能为空")
    @Size(max = 100, message = "区县长度不能超过100")
    @Schema(description = "区县编码", example = "310115", requiredMode = Schema.RequiredMode.REQUIRED)
    private String district;

    @NotBlank(message = "区县名称不能为空")
    @Size(max = 100, message = "区县名称长度不能超过100")
    @Schema(description = "区县名称", example = "浦东新区", requiredMode = Schema.RequiredMode.REQUIRED)
    private String districtName;

    @Size(max = 255, message = "详细地址长度不能超过255")
    @Schema(description = "详细地址", example = "洋山深水港物流园区1号")
    private String address;

    @NotBlank(message = "联系人不能为空")
    @Size(max = 100, message = "联系人长度不能超过100")
    @Schema(description = "联系人", example = "赵磊", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contact;

    @NotBlank(message = "联系人电话不能为空")
    @Size(max = 100, message = "联系人电话长度不能超过100")
    @Schema(description = "联系人电话", example = "021-58885678", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contactPhone;

    @Schema(description = "禁用状态（0启用 1禁用）", example = "0", defaultValue = "0", allowableValues = {"0", "1"})
    private Integer disabledFlag = 0;
}
