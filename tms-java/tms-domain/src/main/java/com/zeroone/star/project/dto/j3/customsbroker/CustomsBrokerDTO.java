package com.zeroone.star.project.dto.j3.customsbroker;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;
import java.io.Serializable;

/**
 * <p>
 * 描述：报关行数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "报关行数据对象")
public class CustomsBrokerDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @NotNull(message = "报关行ID不能为空")
    @Positive(message = "报关行ID必须大于0")
    @Schema(description = "报关行ID", example = "1001", minimum = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long customsBrokerId;

    @NotBlank(message = "报关行简称不能为空")
    @Size(max = 255, message = "报关行简称长度不能超过255")
    @Schema(description = "报关行简称", example = "中外运报关", requiredMode = Schema.RequiredMode.REQUIRED)
    private String customsBrokerShortName;

    @NotBlank(message = "报关行编号不能为空")
    @Size(max = 255, message = "报关行编号长度不能超过255")
    @Schema(description = "报关行编号", example = "SINOTRANS", requiredMode = Schema.RequiredMode.REQUIRED)
    private String customsBrokerCode;

    @Size(max = 255, message = "报关行名称长度不能超过255")
    @Schema(description = "报关行名称", example = "中外运报关有限公司")
    private String customsBrokerName;

    @Size(max = 100, message = "省份长度不能超过100")
    @Schema(description = "省份编码", example = "310000")
    private String province;

    @Size(max = 100, message = "省份名称长度不能超过100")
    @Schema(description = "省份名称", example = "上海市")
    private String provinceName;

    @Size(max = 100, message = "市长度不能超过100")
    @Schema(description = "城市编码", example = "310100")
    private String city;

    @Size(max = 100, message = "城市名称长度不能超过100")
    @Schema(description = "城市名称", example = "上海市")
    private String cityName;

    @Size(max = 100, message = "区县长度不能超过100")
    @Schema(description = "区县编码", example = "310115")
    private String district;

    @Size(max = 100, message = "区县名称长度不能超过100")
    @Schema(description = "区县名称", example = "浦东新区")
    private String districtName;

    @Size(max = 255, message = "详细地址长度不能超过255")
    @Schema(description = "详细地址", example = "浦东新区机场大道100号")
    private String address;

    @Size(max = 100, message = "联系人长度不能超过100")
    @Schema(description = "联系人", example = "李伟")
    private String contact;

    @Size(max = 100, message = "联系人电话长度不能超过100")
    @Schema(description = "联系人电话", example = "021-58881234")
    private String contactPhone;

    @Size(max = 500, message = "备注长度不能超过500")
    @Schema(description = "备注", example = "空运报关业务")
    private String remark;

    @Schema(description = "禁用状态（0启用 1禁用）", example = "0", defaultValue = "0", allowableValues = {"0", "1"})
    private Integer disabledFlag = 0;
}
