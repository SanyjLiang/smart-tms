package com.zeroone.star.project.vo.j1.employee;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.util.List;

/**
 * <p>
 * 描述：员工权限树
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@Schema(description = "员工权限树")
public class EmployeeMenuTreeVO implements Serializable {

    @Schema(type = "string", description = "员工ID", example = "10001")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long employeeId;

    @Schema(description = "菜单树")
    private List<MenuSimpleTreeVO> menuTreeList;

    @Schema(description = "已选中的菜单ID")
    @JsonSerialize(contentUsing = ToStringSerializer.class)
    private List<Long> selectedMenuId;
}
