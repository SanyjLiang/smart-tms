package com.zeroone.star.project.dto.j10.sale;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;
import java.time.LocalDate;
import java.util.List;

/**
 * 销售应收的公共业务筛选条件。
 *
 * @author j10组
 */
@Data
@Schema(description = "销售应收筛选条件；查询和导出使用相同业务筛选，企业范围由登录上下文确定")
public class SalesReceiveFilterDTO {
    @JsonFormat(pattern = "yyyy-MM-dd")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @Schema(description = "业务开始月份，以yyyy-MM-dd传入，按所属月份筛选；不传不限制下界", example = "2026-01-01")
    private LocalDate businessStartDate;

    @JsonFormat(pattern = "yyyy-MM-dd")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @Schema(description = "业务结束月份，以yyyy-MM-dd传入，包含该月份；不传不限制上界", example = "2026-12-01")
    private LocalDate businessEndDate;

    @Schema(description = "销售人员ID列表，不传则不限制销售人员", example = "[15,16]")
    private List<Long> employeeIdList;
}
