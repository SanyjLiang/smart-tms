package com.zeroone.star.project.vo.j10.customer;

import com.zeroone.star.project.dto.j10.customer.CustomerMonthlyCountDTO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import java.util.List;

/** 客户新增月统计结果。 */
@Data
@Schema(description = "客户新增月统计结果")
public class CustomerNewStatisticsVO {
    @Schema(description = "按月份升序排列的12个月新增客户数量，无新增时数量为0", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<CustomerMonthlyCountDTO> monthList;
}
