package com.zeroone.star.project.query.j2.sl.ol;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

/**
 * <p>
 * 描述：操作日志分页条件查询对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author ZhangZikun6666
 * @version 1.0.0
 */
@Schema(description = "操作日志分页条件查询对象")
@Getter
@Setter
@ToString(callSuper = true)
public class OperatorLogQuery extends PageQuery {
    /**
     * 关键字（模糊匹配操作模块、操作内容、请求路径）
     */
    @Schema(description = "关键字（模糊匹配操作模块、操作内容、请求路径）", example = "合同类型")
    private String keyword;

    /**
     * 操作人名称（模糊匹配）
     */
    @Schema(description = "操作人名称（模糊匹配）", example = "王建国")
    private String operateUserName;

    /**
     * 操作开始日期，格式 yyyy-MM-dd
     */
    @Schema(description = "操作开始日期，格式 yyyy-MM-dd", example = "2026-10-01")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate startDate;

    /**
     * 操作结束日期，格式 yyyy-MM-dd
     */
    @Schema(description = "操作结束日期，格式 yyyy-MM-dd", example = "2026-10-31")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate endDate;
}
