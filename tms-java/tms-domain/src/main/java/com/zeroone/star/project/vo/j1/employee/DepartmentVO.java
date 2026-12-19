package com.zeroone.star.project.vo.j1.employee;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 描述：部门信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@Schema(description = "部门信息")
public class DepartmentVO implements Serializable {

    @JsonSerialize(using = ToStringSerializer.class)
    @Schema(description = "部门ID", example = "100")
    private Long departmentId;

    @Schema(description = "部门名称", example = "调度部")
    private String name;

    @Schema(description = "部门负责人姓名", example = "张三")
    private String managerName;

    @JsonSerialize(using = ToStringSerializer.class)
    @Schema(description = "部门负责人ID", example = "10001")
    private Long managerId;

    @JsonSerialize(using = ToStringSerializer.class)
    @Schema(description = "父级部门ID，顶级部门为0或空", example = "0")
    private Long parentId;

    @JsonSerialize(using = ToStringSerializer.class)
    @Schema(description = "企业ID", example = "1")
    private Long enterpriseId;

    @Schema(description = "排序", example = "1")
    private Integer sort;
}
