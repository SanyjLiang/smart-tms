package com.zeroone.star.statistics.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j10.operation.CapitalFlowPageQuery;
import com.zeroone.star.project.query.j10.operation.CapitalFlowSummaryQuery;
import com.zeroone.star.project.vo.j10.operation.CapitalFlowSummaryVO;
import com.zeroone.star.project.vo.j10.operation.PayFlowVO;
import com.zeroone.star.project.vo.j10.operation.ReceiveFlowVO;

public interface CapitalFlowService {

    /**
     * 按企业和日期范围分页查询应收核销流水。
     */
    PageDTO<ReceiveFlowVO> queryReceiveFlow(CapitalFlowPageQuery query, long enterpriseId);

    /**
     * 按企业和日期范围分页查询付款单流水。
     */
    PageDTO<PayFlowVO> queryPayFlow(CapitalFlowPageQuery query, long enterpriseId);

    /**
     * 汇总当前企业在日期范围内的应收和应付已核销金额。
     */
    CapitalFlowSummaryVO queryCapitalFlowSummary(CapitalFlowSummaryQuery query, long enterpriseId);
}
