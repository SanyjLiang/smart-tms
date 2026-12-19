package com.zeroone.star.project.query.j10.statistics;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.time.LocalDate;
import java.util.List;

/**
 * <p>描述：客服日报查询条件</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "客服日报查询条件")
public class CustomerServiceDayStatisticQuery extends PageQuery {

    @NotNull(message = "开始日期不能为空")
    @Schema(description = "开始日期（含），用于过滤 t_order.create_time / t_waybill.create_time / t_pay_order.create_time",
            example = "2026-11-01", requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDate startDate;

    @NotNull(message = "结束日期不能为空")
    @Schema(description = "结束日期（含），用于过滤 t_order.create_time / t_waybill.create_time / t_pay_order.create_time",
            example = "2026-11-30", requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDate endDate;

    @Schema(description = "客服ID列表，对应 t_order.create_user_id（下单人即客服）；为空时统计全部客服",
            example = "[1001,1002]")
    private List<Long> customerServiceIdList;

    @Schema(description = "部门ID，对应 t_employee.department_id；可选，原型页面暂未展示",
            example = "20")
    private Long departmentId;
}
