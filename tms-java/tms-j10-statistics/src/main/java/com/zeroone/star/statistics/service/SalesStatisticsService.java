package com.zeroone.star.statistics.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j10.sale.SalesReceiveFilterDTO;
import com.zeroone.star.project.query.j10.sale.SalesReceiveQuery;
import com.zeroone.star.project.query.j10.sale.SalesTargetQuery;
import com.zeroone.star.project.vo.j10.sale.SalesReceiveVO;
import com.zeroone.star.project.vo.j10.sale.SalesTargetVO;

public interface SalesStatisticsService {
    PageDTO<SalesTargetVO> queryTargets(Long enterpriseId, SalesTargetQuery query);
    PageDTO<SalesReceiveVO> queryReceivables(Long enterpriseId, SalesReceiveQuery query);
    byte[] exportReceivables(Long enterpriseId, SalesReceiveFilterDTO filter);
}
