package com.zeroone.star.j1.profile.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：员工表实体（对应 t_employee，17 个字段与表一一映射）
 * 注意：含登录密码等敏感字段，仅限本服务内部使用，绝不能直接返回前端
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j1-MYFeng66
 * @version 1.0.0
 */
@Data
@TableName("t_employee")
public class Employee {

    /**
     * 主键
     */
    @TableId(value = "employee_id", type = IdType.ASSIGN_ID)
    private Long employeeId;

    /**
     * 登录帐号
     */
    private String loginName;

    /**
     * 登录密码（BCrypt 哈希）
     */
    private String loginPwd;

    /**
     * 员工名称
     */
    private String actualName;

    /**
     * 员工性别(0:男, 1:女, 2:其他)
     */
    private Byte gender;

    /**
     * 手机号码
     */
    private String phone;

    /**
     * 部门id
     */
    private Long departmentId;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 数据范围等级
     */
    private Byte dataScopeLevel;

    /**
     * 上次修改密码时间
     */
    private LocalDateTime lastEditPwdDate;

    /**
     * 是否被禁用(0:否, 1:是)
     */
    private Byte disabledFlag;

    /**
     * 离职状态(0:否, 1:是)
     */
    private Byte leaveFlag;

    /**
     * 是否删除(0:否, 1:是)
     */
    private Byte deletedFlag;

    /**
     * 是否为超级管理员(0:不是, 1:是)
     */
    private Byte administratorFlag;

    /**
     * 备注
     */
    private String remark;

    /**
     * 更新时间（由 MyBatisInit 自动填充）
     */
    private LocalDateTime updateTime;

    /**
     * 创建时间（由 MyBatisInit 自动填充）
     */
    private LocalDateTime createTime;
}
