package com.zeroone.star.tmsap.controller.GetPayListControllers;


import com.zeroone.star.project.j5.ap.GetPayListApis.ExportOrder;
import com.zeroone.star.project.query.j5.ap.straw.OrderQuery;
import com.zeroone.star.tmsap.service.GetPayListServices.ExportOrderService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.GetMapping;

@Controller
@Tag(name = "公用接口")
public class ExportOrderController implements ExportOrder {
    @Resource
    private ExportOrderService exportOrderService;
    /**
     * 导出付款单
     * @param query 分页查询条件
     * @return 响应实体包装 excel表 的字节流
     */
    @GetMapping(value = "/export-order", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @Operation(summary = "导出付款单")
    public ResponseEntity<byte[]> exportOrder(OrderQuery query) {
        return exportOrderService.export(query);
    }

}
