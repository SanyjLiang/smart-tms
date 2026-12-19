package com.zeroone.star.tmsap.service.GetPayListServices;

import com.zeroone.star.project.query.j5.ap.GetApPageListQuery;
import com.zeroone.star.project.vo.j5.ap.ypkb.PayAmountStatisticsVO;

public interface PayAmountStatisticsService_ypkb {
    /**
     * 获取付款单金额统计信息
     * @param query 筛选条件，复用付款单列表的查询对象
     * @return 付款单金额统计信息
     */
    PayAmountStatisticsVO getPayAmountStatistics(GetApPageListQuery query);
}
