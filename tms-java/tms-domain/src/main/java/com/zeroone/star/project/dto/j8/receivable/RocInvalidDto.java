package com.zeroone.star.project.dto.j8.receivable;


import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * <p>
 * 描述： 作废核算类型DTO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 影
 * @version 1.0.0
 */


@Data
@Schema(description = "作废核算类型DTO")
public class RocInvalidDto {

    @Schema(description = "收款单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "收款单ID不能为空")
    @Positive(message = "收款单ID必须为正数")
    private Long receiveOrderId;

    @Schema(description = "作废备注（可不填，默认「作废」）", example = "金额对不上")
    @Size(max = 1000, message = "作废原因最多1000字符")
    private String deleteRemark;

}
