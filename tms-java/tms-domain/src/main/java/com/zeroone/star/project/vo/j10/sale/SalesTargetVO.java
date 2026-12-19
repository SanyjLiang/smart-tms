package com.zeroone.star.project.vo.j10.sale;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import java.time.LocalDateTime;
import java.util.List;

/**
 * 销售目标统计返回数据。
 *
 * @author j10组
 */
@Data
@Schema(description = "销售目标统计行，每名员工一行；分页单位为员工")
public class SalesTargetVO {
    @Schema(description = "员工ID", example = "15")
    private Long employeeId;
    @Schema(description = "员工姓名", example = "张三")
    private String employeeName;
    @Schema(description = "该员工的月目标列表，按月份展示；未设置的月份不承诺补零")
    private List<SalesTargetMonthVO> monthList;
    @Schema(description = "更新人", example = "admin")
    private String updateName;
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "更新时间", example = "2026-11-19 13:16:50")
    private LocalDateTime updateTime;
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "创建时间", example = "2026-11-19 13:16:50")
    private LocalDateTime createTime;
}
