package com.zeroone.star.login.entity.employee;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 员工菜单关联实体，对应 t_employee_menu 表。
 */
@Data
@TableName("t_employee_menu")
public class EmployeeMenu implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "employee_menu_id", type = IdType.INPUT)
    private Long employeeMenuId;
    private Long employeeId;
    private Long menuId;
    private LocalDateTime updateTime;
    private LocalDateTime createTime;
}
