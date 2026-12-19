package com.zeroone.star.project.query.j5.shipper.zzh;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * 获取货主名称列表入参
 * @author j5-zzh
 * @version 1.0.0
 */
@Data
@Schema(description = "获取货主名称列表入参")
public class ShipperNameQuery {

    @Size(max = 50, message = "关键字不能超过50个字符")
    @Schema(description = "关键字，模糊匹配货主名称/货主简称/创建人", example = "易迅")
    private String keyword;

    @Min(value = 1, message = "返回条数最小为1")
    @Max(value = 100, message = "返回条数最大为100")
    @Schema(description = "返回条数上限（不分页，仅限量）", example = "20")
    private Integer limit = 20;
}
