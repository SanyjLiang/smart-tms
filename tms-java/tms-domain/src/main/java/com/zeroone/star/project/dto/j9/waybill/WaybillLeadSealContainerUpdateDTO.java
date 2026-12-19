package com.zeroone.star.project.dto.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;

/**
 * 修改运单箱号和铅封号参数。
 * 数据库表t_waybill的container_number,lead_seal_number字段
 */
@Data
@Schema(description = "修改运单箱号和铅封号参数")
public class WaybillLeadSealContainerUpdateDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @NotNull(message = "运单ID不能为空")
    @Positive(message = "运单ID必须大于0")
    @Schema(description = "运单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;

    @NotBlank(message = "箱号不能为空")
    @Schema(description = "箱号（集装箱号）", example = "TCLU1234567")
    private String containerNumber;

    @Schema(description = "铅封号", example = "SEAL0001")
    @Size(max = 100, message = "铅封号最多100个字符")
    private String leadSealNumber;
}
