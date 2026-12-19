package com.zeroone.star.project.dto.j2.syslog;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.io.Serializable;
import java.time.LocalDate;

/**
 * <p>
 * 描述：单据日志查询数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 王亮
 * @version 1.0.0
 */
@Schema(description = "单据日志查询数据对象")
@Data
public class DataTracerQueryDTO implements Serializable {
    /**
     * 单据类型
     */
    @Schema(description = "单据类型", example = "6")
    private Integer businessType;

    /**
     * 单据ID
     */
    @Schema(description = "单据ID，字符串传输，兼容数据库无符号bigint（最大20位）", example = "18446744073709551615")
    private String businessId;

    /**
     * 操作类型
     */
    @Schema(description = "操作类型 1保存 2更新 3删除 4审核", example = "2")
    private Integer operateType;

    /**
     * 操作人名称
     */
    @Schema(description = "操作人名称，支持模糊匹配", example = "王志强")
    private String operatorName;

    /**
     * 操作时间起
     */
    @Schema(description = "操作时间起，格式 yyyy-MM-dd", example = "2026-10-01")
    @JsonFormat(pattern = "yyyy-MM-dd")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate startDate;

    /**
     * 操作时间止
     */
    @Schema(description = "操作时间止，格式 yyyy-MM-dd，查询时按当天 23:59:59 处理", example = "2026-10-31")
    @JsonFormat(pattern = "yyyy-MM-dd")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate endDate;

    /**
     * 当前页码
     */
    @Schema(description = "当前页码，从 1 开始", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long pageIndex = 1L;

    /**
     * 每页显示最大数据条数
     */
    @Schema(description = "每页显示最大数据条数", example = "10", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long pageSize = 10L;
}
