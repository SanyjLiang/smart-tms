package com.zeroone.star.project.query.j8.transitcost;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Pattern;
import lombok.Data;


/**
 * 工资填报页面查询对象
 * @author smartass
 * @version 1.0
 */
@Data
@Schema(description = "工资填报页面查询对象")
public class SalaryQuery extends PageQuery {

    @Schema(description = "运单号", example = "TYD202603280038")
    @Pattern(regexp = "^$|^TYD\\d{4}(0[1-9]|1[0-2])(0[1-9]|[12]\\d|3[01])\\d{4}$", message = "运单号格式不正确,参考格式：TYD202603280038")
    private String waybillNumber;

    @Schema(description = "司机", example = "谢逊")
    private String driver;

    @Schema(description = "车辆", example = "豫CN478S")
    @Pattern(regexp = "^$|^[\\u4e00-\\u9fa5][A-HJ-NP-Z][A-HJ-NP-Z0-9]{5}$", message = "车牌号格式错误，示例：豫CN478S")
    private String vehicle;

    @Schema(description = "箱号")
    private String boxNum;
}
