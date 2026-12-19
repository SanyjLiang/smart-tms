package com.zeroone.star.statistics.service.operation;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j10.statistics.ScheduleDayStatisticQuery;
import com.zeroone.star.project.vo.j10.statistics.ScheduleDayStatisticVO;
import org.springframework.http.ResponseEntity;

/** 运营日报服务。@author RecursiveEcho */
public interface ScheduleDayStatisticService {
  PageDTO<ScheduleDayStatisticVO> query(ScheduleDayStatisticQuery query, Long enterpriseId);

  ResponseEntity<byte[]> export(ScheduleDayStatisticQuery query, Long enterpriseId);
}
