package com.zeroone.star.project.query.j10.sale;

import com.zeroone.star.project.dto.j10.sale.SalesReceiveFilterDTO;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * 销售应收查询条件。
 *
 * @author j10组
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "销售应收分页查询条件")
public class SalesReceiveQuery extends PageQuery {
    @Valid
    @Schema(description = "业务筛选条件，不传时查询当前企业全部销售应收")
    private SalesReceiveFilterDTO filter;

    public SalesReceiveQuery() {
        setPageIndex(1);
        setPageSize(10);
    }
}
