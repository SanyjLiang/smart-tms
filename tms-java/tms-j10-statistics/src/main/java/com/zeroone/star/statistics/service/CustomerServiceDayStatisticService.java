package com.zeroone.star.statistics.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j10.statistics.CustomerServiceDayStatisticQuery;
import com.zeroone.star.project.vo.j10.statistics.CustomerServiceDayStatisticVO;
import org.springframework.http.ResponseEntity;

/**
 * <p>描述：客服日报统计 Service（各人独立定义，放 service 包）</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
public interface CustomerServiceDayStatisticService {

    /**
     * 查询客服日报统计列表
     *
     * @param query 查询条件
     * @return 客服日报分页数据
     */
    PageDTO<CustomerServiceDayStatisticVO> queryCustomerServiceDayStatistic(CustomerServiceDayStatisticQuery query);

    /**
     * 导出客服日报 Excel
     *
     * @param query 查询条件
     * @return Excel 文件字节流，响应头携带文件名
     */
    ResponseEntity<byte[]> exportCustomerServiceDayStatistic(CustomerServiceDayStatisticQuery query);
}
