package com.zeroone.star.project.dto.j4.bizoffice.costapply;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;
import java.util.Date;
import java.util.List;
import jakarta.validation.constraints.NotEmpty;

/**
 * <p>
 * 新建费用-费用申请新增入参DTO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author MaxEliott
 * @Version 1.0.0
 */

@Data
@Schema(description = "费用申请新增入参DTO")
public class CostApplyAddDTO {
    @NotNull(message = "申请日期不能为空")
    @Schema(description = "申请日期", example = "2026-11-19",requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    private Date applyDate = new Date();


    @Schema(description = "部门ID", example = "101", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long departmentId;

    @NotNull(message = "所属部门不能为空")
    @Schema(description = "部门名称", example = "客服",requiredMode = Schema.RequiredMode.REQUIRED)
    private String departmentName;

    @NotNull(message = "申请人不能为空")
    @Schema(description = "申请人ID", example = "2001",requiredMode = Schema.RequiredMode.REQUIRED)
    private Long applyUserId;

    @Schema(description = "申请说明", example = "出差差旅费报销", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String remark;

    @Valid
    @NotEmpty(message = "费用明细不能为空，最少需要一条")
    @Schema(description = "费用明细行列表", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<CostApplyItemDTO> itemList;
}
