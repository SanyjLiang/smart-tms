package com.zeroone.star.project.query.j7.maintain;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.Size;
import lombok.Data;
import lombok.EqualsAndHashCode;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

/**
 * <p>
 * 描述：保险信息分页查询条件
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author yuji
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "保险信息分页查询条件")
public class InsuranceQuery extends PageQuery {

    @Schema(description = "保单号（模糊查询）", example = "76124")
    @Size(max = 100, message = "保单号不能超过100个字符")
    private String policyNumber;

    @Schema(description = "保险类型：1商业险，2交强险，3超赔险，4雇主责任险，5车船税，6驾乘险",
            example = "1")
    @Min(value = 1, message = "保险类型必须在1到6之间")
    @Max(value = 6, message = "保险类型必须在1到6之间")
    private Integer insuranceType;

    @Schema(description = "保险对象类型：1车辆，2挂车", example = "1")
    @Min(value = 1, message = "保险对象类型只能是1或2")
    @Max(value = 2, message = "保险对象类型只能是1或2")
    private Integer moduleType;

    @Schema(description = "保险公司代码", example = "PICC")
    @Size(max = 100, message = "保险公司代码不能超过100个字符")
    private String insuranceCompanyCode;

    @Schema(description = "到期日期起（含）", example = "2026-01-01")
    @JsonFormat(pattern = "yyyy-MM-dd")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate expireDateStart;

    @Schema(description = "到期日期止（含）", example = "2026-12-31")
    @JsonFormat(pattern = "yyyy-MM-dd")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate expireDateEnd;
}
