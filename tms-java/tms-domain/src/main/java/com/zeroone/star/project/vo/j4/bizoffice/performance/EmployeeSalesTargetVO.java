package com.zeroone.star.project.vo.j4.bizoffice.performance;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述: 业绩目标出参，列表与详情共用。
 * </p>
 * <p>版权: &copy;01星球</p>
 * <p>地址: 01星球总部</p>
 * @author xiaojun
 * @version 1.0.0
 */
@Schema(description = "业绩目标出参")
@Data
public class EmployeeSalesTargetVO {

    private static final long serialVersionUID = 1L;

    /** 主键，对应列 target_id */
    @Schema(description = "业绩目标ID", example = "1")
    private Long targetId;

    /** 员工ID，对应列 employee_id */
    @Schema(description = "员工ID", example = "1")
    private Long employeeId;

    /** 员工姓名，来自 t_employee.actual_name（JOIN 字段） */
    @Schema(description = "员工姓名", example = "张伟")
    private String employeeName;

    /** 部门名称，来自 t_department.name（JOIN 字段） */
    @Schema(description = "部门名称", example = "销售部")
    private String deptName;

    /** 年份，对应列 year */
    @Schema(description = "年份", example = "2026")
    private Integer year;

    /** 月份，对应列 month */
    @Schema(description = "月份", example = "10")
    private Integer month;

    /** 业绩目标金额，对应列 target decimal(10,2) */
    @Schema(description = "业绩目标金额（元）", example = "280000.00")
    private BigDecimal target;

    /** 备注，对应列 remark */
    @Schema(description = "备注", example = "第四季度冲刺目标，环比上浮10%")
    private String remark;

    /** 更新人，对应列 update_name */
    @Schema(description = "更新人", example = "管理员")
    private String updateName;

    /** 创建时间，对应列 create_time */
    @Schema(description = "创建时间", example = "2026-10-01 09:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime createTime;

    /** 更新时间，对应列 update_time */
    @Schema(description = "更新时间", example = "2026-10-01 09:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime updateTime;
}