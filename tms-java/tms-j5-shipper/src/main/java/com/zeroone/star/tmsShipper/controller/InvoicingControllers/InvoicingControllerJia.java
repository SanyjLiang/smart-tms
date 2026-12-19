package com.zeroone.star.tmsShipper.controller.InvoicingControllers;

import com.zeroone.star.project.dto.j5.shipper.jia.ModifyInvoiceDTO;
import com.zeroone.star.tmsShipper.service.InvoicingServices.InvoicingService;
import jakarta.annotation.Resource;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.InvoicingApis.InvoicingApis_jia;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * <p>描述：开票信息</p>
 */
@RestController
@Tag(name = "开票信息")
public class InvoicingControllerJia implements InvoicingApis_jia {

    @Resource
    private InvoicingService invoicingService;

    @Operation(summary = "修改开票")
    @PutMapping("modify-invoice")
    @Override
    public JsonVO<Integer> modifyInvoice(@RequestBody ModifyInvoiceDTO modifyInvoiceDTO) {
        return JsonVO.success(invoicingService.modifyInvoice(modifyInvoiceDTO));
    }

    @Operation(summary = "删除开票")
    @DeleteMapping("delete-invoice")
    @Override
    public JsonVO<Integer> deleteInvoices(@RequestBody List<Long> invoiceIdList) {
        return JsonVO.success(invoicingService.deleteInvoices(invoiceIdList));
    }
}
