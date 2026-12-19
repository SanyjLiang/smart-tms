package com.zeroone.star.project.vo.j10.customer;

import com.zeroone.star.project.dto.j10.customer.CustomerMonthlyCountDTO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import java.util.List;

/** 一个客户的月下单统计。 */
@Data
@Schema(description = "客户下单统计行")
public class CustomerOrderRowVO {
    @Schema(description = "客户（货主）ID", example = "10001", requiredMode = Schema.RequiredMode.REQUIRED)
    private String shipperId;

    @Schema(description = "客户简称", example = "星球物流", requiredMode = Schema.RequiredMode.REQUIRED)
    private String shortName;

    @Schema(description = "按月份升序排列的12个月统计数量，无数据时数量为0", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<CustomerMonthlyCountDTO> monthList;
}
