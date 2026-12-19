package com.zeroone.star.tmsShipper.controller.InvoicingControllers;

import com.zeroone.star.project.dto.j5.shipper.InvoiceDTO;
import com.zeroone.star.project.j5.shipper.ShipperInvoiceApis.ShipperInvoiceApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.InvoiceVO;
import com.zeroone.star.tmsShipper.service.InvoicingServices.InvoicingService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import lombok.AllArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * @author 严家星
 * @version 1.0.0
 * @date 2026/11/21
 */
@Slf4j
@RestController
@Tag(name = "开票信息")
@AllArgsConstructor
public class InvoiceController implements ShipperInvoiceApis {

    private final InvoicingService invoiceService;

    @Override
    @GetMapping("/invoice/list")
    @Operation(summary = "获取开票列表", description = "获取全部未删除的开票信息")
    public JsonVO<List<InvoiceVO>> getInvoiceList() {
        try {
            return invoiceService.getInvoiceList();
        } catch (Exception e) {
            log.error("获取开票列表失败", e);
            return JsonVO.fail("获取开票列表失败");
        }
    }

    @Override
    @PostMapping("/invoice/add")
    @Operation(summary = "新增开票")
    @Parameter(name = "invoiceDTO", description = "开票信息")
    public JsonVO<Long> insertInvoice(@RequestBody InvoiceDTO invoiceDTO) {
        log.info("新增开票信息：{}", invoiceDTO);
        return invoiceService.insertInvoice(invoiceDTO);
    }
}