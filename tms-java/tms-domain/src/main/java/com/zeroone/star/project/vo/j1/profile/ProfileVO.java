package com.zeroone.star.project.vo.j1.profile;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：个人资料视图对象（已脱敏：不含登录密码及内部管理字段）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j1-MYFeng66
 * @version 1.0.0
 */
@Data
@Schema(description = "个人资料视图对象")
public class ProfileVO {

    /**
     * 员工ID
     */
    @Schema(type = "string", description = "员工ID", example = "10", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonSerialize(using = ToStringSerializer.class)
    private Long employeeId;

    /**
     * 登录账号
     */
    @Schema(description = "登录账号", example = "admin", requiredMode = Schema.RequiredMode.REQUIRED)
    private String loginName;

    /**
     * 员工名称
     */
    @Schema(description = "员工名称", example = "零运", requiredMode = Schema.RequiredMode.REQUIRED)
    private String actualName;

    /**
     * 员工性别(0:男, 1:女, 2:其他)
     */
    @Schema(description = "员工性别(0:男, 1:女, 2:其他)", example = "0")
    private Byte gender;

    /**
     * 手机号码
     */
    @Schema(description = "手机号码", example = "13700000001")
    private String phone;

    /**
     * 部门ID
     */
    @Schema(type = "string", description = "部门ID", example = "10")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long departmentId;

    /**
     * 企业ID
     */
    @Schema(type = "string", description = "企业ID", example = "1")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long enterpriseId;

    /**
     * 备注
     */
    @Schema(description = "备注", example = "无")
    private String remark;

    /**
     * 创建时间
     */
    @Schema(description = "创建时间", example = "2026-11-19 10:00:00")
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @Schema(description = "更新时间", example = "2026-11-19 10:00:00")
    private LocalDateTime updateTime;
}
