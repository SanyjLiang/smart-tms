package com.zeroone.star.project.query.j4.bizoffice.pic;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：APP轮播分页查询对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 年年年年
 * @version 1.0.0
 */
@Schema(description = "APP轮播查询类")
@Data
public class PicPageQuery extends PageQuery {
    @Schema(description = "投放类型", example = "1", type = "integer", format = "int32")
    private Integer type;

    @Schema(description = "关键词（按图片标题模糊查询）", example = "图片标题")
    private String title;
}
