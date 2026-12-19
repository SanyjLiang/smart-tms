package com.zeroone.star.j8.transitcost.entity;

import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

/**
 * <p>
 * 员工表（只映射费用模块用到的列）
 * </p>
 * 用于在登录凭证缺少 enterpriseId 时，按登录名反查企业ID与员工ID。
 *
 * @author changmeng
 * @since 2026-11-24
 */
@Data
@TableName("t_employee")
public class Employee {

    /**
     * 员工ID
     */
    private Long employeeId;

    /**
     * 登录账号
     */
    private String loginName;

    /**
     * 所属企业ID
     */
    private Long enterpriseId;

    /**
     * 是否管理员 1 是 0 否
     */
    private Integer administratorFlag;
}
