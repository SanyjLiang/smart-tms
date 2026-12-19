package com.zeroone.star.project.vo.j10.customer;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j10.customer.CustomerMonthlyCountDTO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import java.util.List;

/** 客户下单分页结果及同一筛选条件下的全量合计。 */
@Data
@Schema(description = "客户下单统计结果")
public class CustomerOrderStatisticsVO {
    @Schema(description = "客户分页数据，total为符合条件的客户数，不包含合计行", requiredMode = Schema.RequiredMode.REQUIRED)
    private PageDTO<CustomerOrderRowVO> page;

    @Schema(description = "符合筛选条件的全部客户按月合计，按月份升序固定返回12项，不占分页条数", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<CustomerMonthlyCountDTO> totalMonthList;
}
