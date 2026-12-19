package com.zeroone.star.project.vo.j1.employee;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 描述：员工信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@Schema(description = "员工信息")
public class EmployeeVO implements Serializable {

    @JsonSerialize(using = ToStringSerializer.class)
    @Schema(type = "string", description = "员工ID", example = "10001")
    private Long employeeId;

    @Schema(description = "登录账号", example = "zhangsan")
    private String loginName;

    @Schema(description = "性别：0未知、1男、2女", example = "1")
    private Integer gender;

    @Schema(description = "员工姓名", example = "张三")
    private String actualName;

    @Schema(description = "手机号", example = "13800000000")
    private String phone;

    @JsonSerialize(using = ToStringSerializer.class)
    @Schema(type = "string", description = "部门ID", example = "100")
    private Long departmentId;

    @Schema(description = "是否离职", example = "false")
    private Boolean leaveFlag;

    @Schema(description = "是否禁用", example = "false")
    private Boolean disabledFlag;

    @Schema(description = "是否超级管理员", example = "false")
    private Boolean administratorFlag;

    @Schema(description = "部门名称", example = "调度部")
    private String departmentName;

    @Schema(type = "string", description = "企业ID", example = "1")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long enterpriseId;

    @Schema(description = "创建时间", example = "2026-11-19T10:00:00")
    private LocalDateTime createTime;

    @Schema(description = "角色ID列表")
    @JsonSerialize(contentUsing = ToStringSerializer.class)
    private List<Long> roleIdList;

    @Schema(description = "角色名称列表")
    private List<String> roleNameList;
}
