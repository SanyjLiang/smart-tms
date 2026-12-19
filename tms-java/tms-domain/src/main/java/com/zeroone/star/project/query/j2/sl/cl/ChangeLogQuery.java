package com.zeroone.star.project.query.j2.sl.cl;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

/**
 * <p>描述：更新日志查询对象</p>
 *
 * @author 你的名字
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "更新日志查询参数")
public class ChangeLogQuery extends PageQuery {

    @Schema(description = "版本号（模糊查询）", example = "1.2")
    private String version;

    @Schema(description = "更新类型：1-特大版本，2-功能更新，3-bug修复", example = "2")
    private Integer type;

    @Schema(description = "发布人（模糊查询）", example = "张")
    private String publishAuthor;

    @Schema(description = "开始日期", example = "2026-01-01")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate startDate;

    @Schema(description = "结束日期", example = "2026-12-31")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate endDate;
}
