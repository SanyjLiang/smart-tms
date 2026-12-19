package com.zeroone.star.project.query.j7.maintain;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.time.LocalDate;

/**
 * <p>
 * 描述：维修列表查询对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "维修查询对象")
public class RepairQuery extends PageQuery {

    private static final long serialVersionUID = 1L;

    @Schema(description = "创建时间起（含当天）", example = "2026-03-01")
    private LocalDate createTimeStart;

    @Schema(description = "创建时间止（含当天）", example = "2026-03-31")
    private LocalDate createTimeEnd;

    /**
     * 无参构造：给分页参数设置默认值，避免前端不传时 PageQuery 的 long 默认为 0 触发 @Min 校验失败
     */
    public RepairQuery() {
        setPageIndex(1L);
        setPageSize(10L);
    }
}
