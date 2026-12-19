package com.zeroone.star.project.query.j4.bizoffice.performance;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述: 员工选择查询类
 * </p>
 * <p>版权: &copy;01星球</p>
 * <p>地址: 01星球总部</p>
 * @author xiaojun
 * @version 1.0.0
 */
@Schema(description = "员工选择查询类")
@Data
@EqualsAndHashCode(callSuper = true)
public class EmployeeQuery extends PageQuery {

    @Schema(description = "员工姓名（模糊匹配）", example = "张")
    private String keyword;
}