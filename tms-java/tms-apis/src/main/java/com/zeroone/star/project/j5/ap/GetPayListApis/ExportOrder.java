package com.zeroone.star.project.j5.ap.GetPayListApis;

import com.zeroone.star.project.query.j5.ap.straw.OrderQuery;
import org.springframework.http.ResponseEntity;

public interface ExportOrder {
    /**
     * 导出付款单
     * @param query 分页查询条件
     * @return 生成的excel文件字节流包装后的响应实体
     */
    ResponseEntity<byte[]> exportOrder(OrderQuery query);
}
