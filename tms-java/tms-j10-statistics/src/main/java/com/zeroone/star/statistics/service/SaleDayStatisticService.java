package com.zeroone.star.statistics.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j10.sale.SaleDayStatisticQuery;
import com.zeroone.star.project.vo.j10.sale.SaleDayStatisticVO;
import org.springframework.http.ResponseEntity;

/**
 * <p>
 * 描述：销售日报统计业务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
public interface SaleDayStatisticService {

    /**
     * 查询销售日报统计列表
     *
     * @param query 查询条件
     * @return 销售日报分页数据
     */
    PageDTO<SaleDayStatisticVO> querySaleDayStatisticList(SaleDayStatisticQuery query);

    /**
     * 导出销售日报 Excel
     *
     * @param query 查询条件
     * @return Excel 文件字节流，响应头携带文件名
     */
    ResponseEntity<byte[]> exportSaleDayStatisticList(SaleDayStatisticQuery query);
}
