package com.zeroone.star.project.query.j1.role;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * 角色员工列表查询条件
 *
 * 一. roleId 必填，用于限定查询某个角色下的员工
 *
 * 二. actualName、loginName、phone 为可选条件，均按模糊匹配
 *
 * 三. 分页参数继承自 PageQuery
 *
 * @author lsj
 * @since 2026-11-18
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "角色员工列表查询条件")
public class RoleEmployeeQuery extends PageQuery {

    @NotNull(message = "角色编号不能为空")
    @Schema(description = "角色编号", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long roleId;

    @Schema(description = "员工姓名，模糊匹配", example = "张")
    private String actualName;

    @Schema(description = "登录帐号，模糊匹配", example = "zhangsan")
    private String loginName;

    @Schema(description = "手机号码，模糊匹配", example = "138")
    private String phone;
}
