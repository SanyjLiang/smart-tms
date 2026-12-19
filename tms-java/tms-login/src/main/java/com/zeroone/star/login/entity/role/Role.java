package com.zeroone.star.login.entity.role;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 角色实体，对应 t_role 表。
 */
@Data
@TableName("t_role")
public class Role implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "role_id", type = IdType.INPUT)
    private Long roleId;
    private Long enterpriseId;
    private String roleCode;
    private String roleName;
    private Integer systemFlag;
    private String remark;
    private LocalDateTime updateTime;
    private LocalDateTime createTime;
}
