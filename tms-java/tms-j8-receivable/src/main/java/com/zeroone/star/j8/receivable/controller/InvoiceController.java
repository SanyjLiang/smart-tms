package com.zeroone.star.j8.receivable.controller;


import com.zeroone.star.j8.receivable.service.IInvoiceService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceApplyDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceModifyDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceVoidDTO;
import com.zeroone.star.project.j8.receivable.InvoiceApis;
import com.zeroone.star.project.query.j8.receivable.InvoiceQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.receivable.InvoiceVO;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：开票接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Violet Evergarden
 * @version 1.0.0
 */

@Slf4j
@RestController
@RequestMapping("/invoice")
public class InvoiceController implements InvoiceApis {

    @Resource
    private IInvoiceService invoiceService;

    @Override
    public JsonVO<PageDTO<InvoiceVO>> queryPage(InvoiceQuery query) {
        try {
            return JsonVO.success(invoiceService.listInvoicePage(query));
        } catch (IllegalArgumentException e) {
            return JsonVO.fail(e.getMessage());
        } catch (Exception e) {
            log.error("查询开票列表失败", e);
            return JsonVO.fail("查询开票列表失败，请稍后重试");
        }
    }

    @Override
    public JsonVO<Void> apply(InvoiceApplyDTO dto) {
        try {
            invoiceService.applyInvoice(dto);
            return JsonVO.success(null);
        } catch (IllegalArgumentException e) {
            return JsonVO.fail(e.getMessage());
        } catch (Exception e) {
            log.error("开票失败，入参：{}", dto, e);
            return JsonVO.fail("开票失败，请稍后重试");
        }
    }

    @Override
    public JsonVO<Void> voidApply(InvoiceVoidDTO dto) {
        try {
            invoiceService.voidInvoice(dto);
            return JsonVO.success(null);
        } catch (IllegalArgumentException e) {
            return JsonVO.fail(e.getMessage());
        } catch (Exception e) {
            log.error("作废开票申请失败，入参：{}", dto, e);
            return JsonVO.fail("作废开票申请失败，请稍后重试");
        }
    }

    @Override
    public JsonVO<Void> modify(InvoiceModifyDTO dto) {
        try {
            invoiceService.modifyInvoice(dto);
            return JsonVO.success(null);
        } catch (IllegalArgumentException e) {
            return JsonVO.fail(e.getMessage());
        } catch (Exception e) {
            log.error("修改开票信息失败，入参：{}", dto, e);
            return JsonVO.fail("修改开票信息失败，请稍后重试");
        }
    }
}
