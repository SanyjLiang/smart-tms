package com.zeroone.star.project.query.j2.sm.dd;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：字典类型条件分页查询参数
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 世界
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "字典类型条件分页查询参数")
public class DictTypeQuery extends PageQuery {

    @Schema(description = "名称或编码关键字，去除首尾空格后忽略大小写匹配", example = "车辆", defaultValue = "")
    private String keyword = "";

    public DictTypeQuery() {
        setPageIndex(1);
        setPageSize(10);
    }

    @Override
    @Max(value = 50, message = "每页条数不能超过50")
    @Schema(description = "每页条数，范围1至50，页面提供5、10、20、50", defaultValue = "10")
    public long getPageSize() {
        return super.getPageSize();
    }

    @Override
    @Schema(description = "查询页码，从1开始，越界时修正到末页", defaultValue = "1")
    public long getPageIndex() {
        return super.getPageIndex();
    }

    public void setKeyword(String keyword) {
        this.keyword = keyword == null ? "" : keyword.trim();
    }

}
