package com.zeroone.star.project.query.j10.customer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDate;

/**
 * <p>
 * 描述：客户毛利查询和导出共用的筛选条件
 * </p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j10组-Eye
 * @version 1.0.0
 */
@Data
@Schema(description = "客户毛利筛选条件")
public class CustomerProfitFilterQuery {

    @Schema(description = "客户（货主）名称关键字，为空表示全部",
            example = "易运科技")
    private String shipperName;

    @Schema(description = "运输类型：10长途 20短驳(内部) 30短驳(外部)；为空表示全部",
            allowableValues = {"10", "20", "30"}, example = "20")
    private Integer transportMode;

    @Schema(description = "所属销售（业务负责人）；为空表示全部",
            example = "张三")
    private String managers;

    @Schema(description = "业务开始月份，默认当天所在月的 1 号",
            example = "2026-11", defaultValue = "当月1号")
    private LocalDate startDate = LocalDate.now().withDayOfMonth(1);

    @Schema(description = "业务结束月份，默认当天所在月的 1 号",
            example = "2026-11", defaultValue = "当月1号")
    private LocalDate endDate = LocalDate.now().withDayOfMonth(1);

    @Schema(description = "排除状态，该字段对于前端界面隐藏",hidden = true)
    private Integer excludeStatus;
}
