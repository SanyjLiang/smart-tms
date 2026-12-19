package com.zeroone.star.project.dto.j9.route;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

@Data
@Schema(description = "路线地点")
public class RouteLocationDTO {

    @NotNull(message = "地点类型不能为空")
    @Min(value = 1, message = "地点类型只允许 1 至 4")
    @Max(value = 4, message = "地点类型只允许 1 至 4")
    @Schema(description = "地点类型：1-提箱，2-装货，3-卸货，4-还箱", example = "1")
    private Integer type;

    @NotBlank(message = "省份编码不能为空")
    @Size(max = 100)
    @Schema(description = "省份编码", example = "410000")
    private String province;

    @NotBlank(message = "省份名称不能为空")
    @Size(max = 100)
    @Schema(description = "省份名称", example = "河南省")
    private String provinceName;

    @NotBlank(message = "城市编码不能为空")
    @Size(max = 100)
    @Schema(description = "城市编码", example = "410300")
    private String city;

    @NotBlank(message = "城市名称不能为空")
    @Size(max = 100)
    @Schema(description = "城市名称", example = "洛阳市")
    private String cityName;

    @Size(max = 100)
    @Schema(description = "区县编码", example = "410311")
    private String district;

    @Size(max = 100)
    @Schema(description = "区县名称", example = "洛龙区")
    private String districtName;

    @Size(max = 255)
    @Schema(description = "详细地址", example = "开元大道 228 号")
    private String address;

    @Size(max = 100)
    @Schema(description = "联系人", example = "张三")
    private String contactName;

    @Size(max = 100)
    @Schema(description = "联系电话", example = "13800000000")
    private String contactPhone;
}
