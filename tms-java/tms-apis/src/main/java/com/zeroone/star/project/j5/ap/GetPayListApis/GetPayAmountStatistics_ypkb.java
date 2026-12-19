package com.zeroone.star.project.j5.ap.GetPayListApis;

import com.zeroone.star.project.query.j5.ap.GetApPageListQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.ap.ypkb.PayAmountStatisticsVO;

public interface GetPayAmountStatistics_ypkb {
    /**
     * 获取付款单金额统计信息
     * @param query 筛选条件，复用付款单列表的查询对象
     * @return 付款单金额统计信息
     */
    JsonVO<PayAmountStatisticsVO> getPayAmountStatistics(GetApPageListQuery query);
}
