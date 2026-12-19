package com.zeroone.star.statistics.entity;

import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;
import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@TableName("t_employee_sales_target")
public class EmployeeSalesTargetDO {
    @TableId
    private Long targetId;
    private Long enterpriseId;
    private Long employeeId;
    private Integer year;
    private Integer month;
    private BigDecimal target;
    private String remark;
    private String updateName;
    private LocalDateTime updateTime;
    private LocalDateTime createTime;
}
