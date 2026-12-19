package com.zeroone.star.project.vo.j1.employee;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.ToString;

import java.util.List;

/**
 * <p>
 * 描述：部门树节点
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@ToString(callSuper = true)
@Schema(description = "部门树节点")
public class DepartmentTreeVO extends DepartmentVO {

    @JsonSerialize(using = ToStringSerializer.class)
    @Schema(description = "同级上一个元素ID", example = "99")
    private Long preId;

    @JsonSerialize(using = ToStringSerializer.class)
    @Schema(description = "同级下一个元素ID", example = "101")
    private Long nextId;

    @Schema(description = "子部门列表")
    private List<DepartmentTreeVO> children;

    @JsonSerialize(contentUsing = ToStringSerializer.class)
    @Schema(description = "自己和所有递归子部门ID集合")
    private List<Long> selfAndAllChildrenIdList;
}
