package com.zeroone.star.project.dto.j10.statistics;

import com.zeroone.star.project.vo.j10.statistics.WaybillProfitVO;
import java.math.BigDecimal;
import lombok.Data;
import lombok.EqualsAndHashCode;

/** 运单基础数据，额外带 taxPoint（税点）用于倒算税额。@author RecursiveEcho */
@Data
@EqualsAndHashCode(callSuper = true)
public class WaybillReportDTO extends WaybillProfitVO {
    private BigDecimal taxPoint;
}
