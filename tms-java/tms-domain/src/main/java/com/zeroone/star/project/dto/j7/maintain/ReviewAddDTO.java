package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.Digits;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：新增审车传输对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@Schema(description = "新增审车数据对象")
public class ReviewAddDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "车辆ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "车辆ID不能为空")
    private Long vehicleId;

    @Schema(description = "企业ID", example = "1")
    private Long enterpriseId;

    @Schema(description = "审车人", example = "张三")
    @Size(max = 100, message = "审车人长度不能超过100")
    private String reviewPerson;

    @Schema(description = "审车费用", example = "300.00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "审车费用不能为空")
    @DecimalMin(value = "0", message = "审车费用不能为负数")
    @Digits(integer = 8, fraction = 2, message = "审车费用最多8位整数、2位小数")
    private BigDecimal reviewAmount;

    @Schema(description = "审车地点", example = "XX车管所")
    @Size(max = 200, message = "审车地点长度不能超过200")
    private String reviewPlant;

    @Schema(description = "备注", example = "备注信息")
    @Size(max = 200, message = "备注长度不能超过200")
    private String remark;

    @Schema(description = "审车时间", example = "2026-11-19 10:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "审车时间不能为空")
    private LocalDateTime reviewDate;
}
