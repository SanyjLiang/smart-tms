package com.zeroone.star.project.dto.j3.businessdata.costitem;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 描述：费用项目数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j6
 * @since 2026-11-17
 */
@Data
@Schema(description = "费用项目数据对象")
public class CostItemDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "编号")
    private Long id;

    @Schema(description = "项目名称")
    private String name;

    @Schema(description = "排序")
    private Integer seq;

    @Schema(description = "类型（1应付 50应收）")
    private Integer type;

    @Schema(description = "分类（1运费 10异常费用 15油卡 100其他）")
    private Integer category;

    @Schema(description = "备注")
    private String remark;

}
