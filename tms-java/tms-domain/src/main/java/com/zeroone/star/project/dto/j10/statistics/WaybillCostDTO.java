package com.zeroone.star.project.dto.j10.statistics;

import java.math.BigDecimal;
import lombok.Data;

/**
 * 运单费用中间载体：运营日报用 {@code costItemCategory} 区分派车费与油卡费；运单利润用它批量回填应收/应付明细。
 *
 * @author RecursiveEcho
 */
@Data
public class WaybillCostDTO {
    private Long waybillId;
    private Long costItemId;
    private Integer costItemCategory;
    private BigDecimal costAmount;
}
