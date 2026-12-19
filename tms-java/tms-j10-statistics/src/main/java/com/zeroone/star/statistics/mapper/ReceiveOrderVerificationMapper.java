package com.zeroone.star.statistics.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.query.j10.operation.CapitalFlowPageQuery;
import com.zeroone.star.project.query.j10.operation.CapitalFlowSummaryQuery;
import com.zeroone.star.statistics.entity.ReceiveFlowRow;
import com.zeroone.star.statistics.entity.ReceiveOrderVerification;
import org.apache.ibatis.annotations.Param;

import java.math.BigDecimal;

/**
 * <p>
 * 收款单-核销记录 Mapper 接口
 * </p>
 *
 * @author xiaohan
 * @since 2026-11-25
 */
public interface ReceiveOrderVerificationMapper extends BaseMapper<ReceiveOrderVerification> {

    Page<ReceiveFlowRow> selectReceiveFlowPage(
            Page<ReceiveFlowRow> page,
            @Param("query") CapitalFlowPageQuery query,
            @Param("enterpriseId") long enterpriseId,
            @Param("excludedCheckStatus") int excludedCheckStatus);

    BigDecimal sumReceiveFlowAmount(
            @Param("query") CapitalFlowSummaryQuery query,
            @Param("enterpriseId") long enterpriseId,
            @Param("excludedCheckStatus") int excludedCheckStatus);
}
