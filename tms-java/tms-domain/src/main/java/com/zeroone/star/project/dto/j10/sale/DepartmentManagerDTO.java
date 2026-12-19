package com.zeroone.star.project.dto.j10.sale;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：部门负责人信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Data
@Schema(description = "部门负责人信息")
public class DepartmentManagerDTO {

    @Schema(description = "部门ID")
    private Long departmentId;

    @Schema(description = "部门负责人ID")
    private Long managerId;

    @Schema(description = "部门负责人姓名")
    private String managerName;
}
