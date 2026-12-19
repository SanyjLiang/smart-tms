package com.zeroone.star.statistics.service.waybill;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j10.statistics.WaybillProfitQuery;
import com.zeroone.star.project.vo.j10.statistics.WaybillProfitVO;
import org.springframework.http.ResponseEntity;

/** 运单利润服务。@author RecursiveEcho */
public interface WaybillProfitService {
    PageDTO<WaybillProfitVO> query(WaybillProfitQuery query, long enterpriseId);

    ResponseEntity<byte[]> export(WaybillProfitQuery query, long enterpriseId);
}
