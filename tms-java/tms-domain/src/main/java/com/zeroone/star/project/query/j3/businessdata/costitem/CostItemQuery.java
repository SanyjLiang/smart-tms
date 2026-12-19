package com.zeroone.star.project.query.j3.businessdata.costitem;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：费用项目查询对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j6
 * @since 2026-11-17
 */
@Data
@Schema(description = "费用项目查询对象")
public class CostItemQuery extends PageQuery {

    @Schema(description = "费用项目名称")
    private String name;
}
