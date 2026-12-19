package com.zeroone.star.statistics.mapper;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.query.j10.operation.CapitalFlowPageQuery;
import com.zeroone.star.project.query.j10.operation.CapitalFlowSummaryQuery;
import com.zeroone.star.statistics.entity.PayFlowRow;
import org.apache.ibatis.annotations.Param;

import java.math.BigDecimal;

public interface PayOrderMapper {

    Page<PayFlowRow> selectPayFlowPage(
            Page<PayFlowRow> page,
            @Param("query") CapitalFlowPageQuery query,
            @Param("enterpriseId") long enterpriseId,
            @Param("excludedAuditStatus") int excludedAuditStatus);

    BigDecimal sumVerifiedPayFlowAmount(
            @Param("query") CapitalFlowSummaryQuery query,
            @Param("enterpriseId") long enterpriseId,
            @Param("excludedAuditStatus") int excludedAuditStatus);
}
