package com.zeroone.star.project.query.j9.route;


import com.fasterxml.jackson.annotation.JsonIgnore;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.AssertTrue;
import jakarta.validation.constraints.Size;
import lombok.Data;
import lombok.EqualsAndHashCode;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "路线分页查询参数")
public class RoutePageQuery extends PageQuery {
    /**
     * 初始化分页默认值。
     * 父类 pageIndex/pageSize 是基本类型 long，请求里不传时值为 0，会被父类 @Min(1) 判成非法参数，
     * 所以这里给一个可用默认值（与 OrderPageQuery 保持一致：第 1 页、每页 10 条）。
     */
    public RoutePageQuery() {
        setPageIndex(1);
        setPageSize(10);
    }

    @Schema(description = "关键字：路线名称/创建人",example="洛阳")
    @Size(max = 50, message = "关键字长度不能超过50")
    private String keyword;

    @Schema(implementation = Long.class, description = "路线运输类型：1002998-集装箱，1002996-普货",
            example = "1002998", allowableValues = {"1002998", "1002996"})
    private Long routeType;

    @Schema(implementation = Boolean.class, description = "路线状态：false-启用，true-禁用，省略时查询全部", example = "false")
    private Boolean disabledFlag;

    @Schema(description = "创建时间-开始", example = "2026-11-01")
    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    private LocalDate createTimeStart;

    @Schema(description = "创建时间-结束", example = "2026-11-19")
    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    private LocalDate createTimeEnd;

    @JsonIgnore
    @AssertTrue(message = "路线类型只允许 1002998 或 1002996")
    public boolean isRouteTypeValid() {
        return routeType == null || routeType == 1002998L || routeType == 1002996L;
    }

    @JsonIgnore
    @AssertTrue(message = "创建时间开始日期不能晚于结束日期")
    public boolean isCreateTimeRangeValid() {
        return createTimeStart == null || createTimeEnd == null
                || !createTimeStart.isAfter(createTimeEnd);
    }


}
