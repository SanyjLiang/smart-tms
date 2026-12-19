package com.zeroone.star.login.entity.role;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 角色员工关联实体，对应 t_role_employee 表。
 */
@Data
@TableName("t_role_employee")
public class RoleEmployee implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "id", type = IdType.INPUT)
    private Long id;
    private Long roleId;
    private Long employeeId;
    private LocalDateTime updateTime;
    private LocalDateTime createTime;
}
