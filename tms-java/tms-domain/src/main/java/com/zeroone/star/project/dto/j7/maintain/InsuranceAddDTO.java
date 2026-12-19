package com.zeroone.star.project.dto.j7.maintain;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Digits;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDate;

/**
 * <p>
 * 描述：新增保险信息入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author yuji
 * @version 1.0.0
 */
@Data
@Schema(description = "新增保险信息入参")
public class InsuranceAddDTO {

    @Schema(description = "保险对象类型：1车辆，2挂车", example = "1",
            allowableValues = {"1", "2"}, requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "保险对象类型不能为空")
    @Min(value = 1, message = "保险对象类型只能是1或2")
    @Max(value = 2, message = "保险对象类型只能是1或2")
    private Integer moduleType;

    @Schema(description = "保险对象ID", example = "1001",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "保险对象ID不能为空")
    private Long moduleId;

    @Schema(description = "保险公司代码", example = "PICC",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "保险公司不能为空")
    @Size(max = 100, message = "保险公司代码不能超过100个字符")
    private String insuranceCompanyCode;

    @Schema(description = "保单号", example = "76124s2215691",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "保单号不能为空")
    @Size(max = 100, message = "保单号不能超过100个字符")
    private String policyNumber;

    @Schema(description = "保险类型：1商业险，2交强险，3超赔险，4雇主责任险，5车船税，6驾乘险",
            example = "1", allowableValues = {"1", "2", "3", "4", "5", "6"},
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "保险类型不能为空")
    @Min(value = 1, message = "保险类型必须在1到6之间")
    @Max(value = 6, message = "保险类型必须在1到6之间")
    private Integer insuranceType;

    @Schema(description = "保险金额", example = "1000.00",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "保险金额不能为空")
    @DecimalMin(value = "0.00", message = "保险金额不能小于0")
    @Digits(integer = 9, fraction = 2, message = "保险金额最多9位整数和2位小数")
    private BigDecimal insuranceAmount;

    @Schema(description = "保险单费用", example = "500.00",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "保险单费用不能为空")
    @DecimalMin(value = "0.00", message = "保险单费用不能小于0")
    @Digits(integer = 9, fraction = 2, message = "保险单费用最多9位整数和2位小数")
    private BigDecimal policyInsuranceAmount;

    @Schema(description = "投保时间", example = "2026-01-01",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "投保时间不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate effectDate;

    @Schema(description = "有效期至", example = "2026-12-31",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "有效期至不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate expireDate;

    @Schema(description = "登记日期", example = "2026-01-01")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate enrollDate;

    @Schema(description = "附件地址", example = "group1/M00/00/00/insurance.pdf")
    @Size(max = 100, message = "附件地址不能超过100个字符")
    private String attachment;

    @Schema(description = "备注", example = "年度商业险")
    @Size(max = 500, message = "备注不能超过500个字符")
    private String remark;
}
