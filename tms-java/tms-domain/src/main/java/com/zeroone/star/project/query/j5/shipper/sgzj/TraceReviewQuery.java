package com.zeroone.star.project.query.j5.shipper.sgzj;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDateTime;

@Data
@Schema(description = "货主跟进记录查询条件")
public class TraceReviewQuery extends PageQuery {
    @Schema(description = "货主ID", example = "20001")
    @NotNull(message = "货主ID不能为空")
    private Long shipperId;

    @Schema(description = "员工ID", example = "10001")
    private Long employeeId;

    @Schema(description = "跟进方式", example = "1")
    private Integer trackWay;

    @Schema(description = "联系人", example = "张三")
    private String intervieweeName;

    @Schema(description = "跟进开始时间", example = "2026-11-01 00:00:00")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime trackTimeStart;

    @Schema(description = "跟进结束时间", example = "2026-11-30 23:59:59")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime trackTimeEnd;
}
