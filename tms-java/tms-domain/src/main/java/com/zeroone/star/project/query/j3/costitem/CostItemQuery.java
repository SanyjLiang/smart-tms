package com.zeroone.star.project.query.j3.costitem;

import com.zeroone.star.project.query.PageQuery;
import com.zeroone.star.project.validation.j3.costitem.CostItemCategory;
import com.zeroone.star.project.validation.j3.costitem.CostItemType;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Size;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：费用项目查询对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Sherry
 * @since 2026-11-20
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "费用项目查询条件")
public class CostItemQuery extends PageQuery {

    @Max(value = 100, message = "每页条数不能超过100")
    @Override
    public long getPageSize() {
        return super.getPageSize();
    }

    @Size(max = 100, message = "费用项目名称不能超过100个字符")
    @Schema(description = "费用项目名称（模糊查询）", example = "运费", maxLength = 100)
    private String name;

    @Schema(description = "类型：1 应付，50 应收；不传表示全部", type = "integer", example = "1")
    @CostItemType
    private Integer type;

    @Schema(description = "分类：1 运费，10 异常费用，15 油卡，100 其他；不传表示全部",
            type = "integer", example = "1")
    @CostItemCategory
    private Integer category;

}
