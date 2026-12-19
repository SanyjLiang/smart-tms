package com.zeroone.star.project.dto.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.Pattern;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.util.List;

/**
 * 工资填报页面确认和反确认操作对象
 *
 * @author smartass, lilili
 * @version 1.1
 */
@Data
@Schema(description = "工资填报页面确认和反确认操作对象")
public class SalaryConfirmFlagDTO {

    @Schema(description = "确认状态", example = "已确认")
    @NotBlank(message = "不能为空")
    @Pattern(regexp = "^(已确认|未确认)$", message = "确认状态只能是'已确认'或'未确认'")
    private String confirmFlag;

    @Schema(description = "运单号列表（批量确认/反确认，按运单号定位工资记录）",
            example = "[\"TYD202603280019\",\"TYD202603280038\"]")
    @NotEmpty(message = "运单号列表不能为空")
    @Size(max = 100, message = "一次最多操作100条")
    private List<String> waybillNumbers;
}
