package com.zeroone.star.project.dto.j3.costitem;

import com.zeroone.star.project.validation.j3.costitem.CostItemCategory;
import com.zeroone.star.project.validation.j3.costitem.CostItemType;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 描述：修改费用项目数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Sherry
 * @since 2026-11-20
 */
@Data
@Schema(description = "修改费用项目请求参数")
public class CostItemDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @NotNull(message = "费用项目编号不能为空")
    @Positive(message = "费用项目编号必须大于0")
    @Schema(description = "费用项目编号", defaultValue = "1",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Long costItemId;

    @NotBlank(message = "费用项目名称不能为空")
    @Size(min = 1, max = 100, message = "费用项目名称长度必须在1到100个字符之间")
    @Schema(description = "项目名称", defaultValue = "基础运费",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String name;

    @NotNull(message = "排序不能为空")
    @Min(value = 0, message = "排序不能小于0")
    @Schema(description = "排序", defaultValue = "1",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer seq;

    @NotNull(message = "费用类型不能为空")
    @CostItemType
    @Schema(description = "类型：1 应付，50 应收", defaultValue = "1",
            requiredMode = Schema.RequiredMode.REQUIRED,
            allowableValues = {"1", "50"})
    private Integer type;

    @NotNull(message = "费用分类不能为空")
    @CostItemCategory
    @Schema(description = "分类：1 运费，10 异常费用，15 油卡，100 其他",
            defaultValue = "1", requiredMode = Schema.RequiredMode.REQUIRED,
            allowableValues = {"1", "10", "15", "100"})
    private Integer category;

    @Size(max = 1000, message = "费用项目备注不能超过1000个字符")
    @Schema(description = "备注", defaultValue = "正常运输的基础运费")
    private String remark;
}
