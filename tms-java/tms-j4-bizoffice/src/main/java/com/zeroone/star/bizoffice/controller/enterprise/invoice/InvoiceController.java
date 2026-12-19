package com.zeroone.star.bizoffice.controller.enterprise.invoice;

import com.zeroone.star.bizoffice.annotation.OperateLog;
import com.zeroone.star.bizoffice.service.enterprise.invoice.IInvoiceService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice.InvoiceAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice.InvoiceUpdateDTO;
import com.zeroone.star.project.j4.bizoffice.enterprise.invoice.InvoiceApis;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.invoice.InvoiceQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.invoice.InvoiceVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：发票信息控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
@RestController
@RequestMapping("/enterprise/invoice")
@Tag(name = "发票信息", description = "企业开票信息的查询、新建、修改与删除接口")
@Validated
public class InvoiceController implements InvoiceApis {

    @Resource
    private IInvoiceService invoiceService;

    /**
     * 获取发票列表（条件+分页），查询条件由 Spring 从查询参数绑定
     */
    @Override
    @GetMapping("/query-invoice-page")
    @Operation(summary = "获取发票列表（条件+分页）",
            description = "按关键字（开票抬头/银行账户/创建人）与查询日期区间分页查询发票信息，日期格式 yyyy-MM-dd")
    public JsonVO<PageDTO<InvoiceVO>> queryInvoicePage(@Validated InvoiceQuery query) {
        return JsonVO.success(invoiceService.listInvoicePage(query));
    }

    /**
     * 新建发票信息
     */
    @Override
    @OperateLog(module = "发票信息", content = "新建发票信息")
    @PostMapping("/add-invoice")
    @Operation(summary = "新建发票",
            description = "新建一条企业发票信息，返回操作结果")
    public JsonVO<String> addInvoice(@Validated @RequestBody InvoiceAddDTO dto) {
        return invoiceService.addInvoice(dto)
                ? JsonVO.success("新建成功")
                : JsonVO.fail("新建失败");
    }

    /**
     * 修改发票信息
     */
    @Override
    @OperateLog(module = "发票信息", content = "修改发票信息")
    @PutMapping("/modify-invoice")
    @Operation(summary = "修改发票",
            description = "按发票ID修改发票信息，业务层需校验该发票是否属于当前企业")
    public JsonVO<String> modifyInvoice(@Validated @RequestBody InvoiceUpdateDTO dto) {
        invoiceService.updateInvoice(dto);
        return JsonVO.success("修改成功");
    }

    /**
     * 删除发票信息
     */
    @Override
    @OperateLog(module = "发票信息", content = "删除发票信息")
    @DeleteMapping("/remove-invoice/{invoiceId}")
    @Operation(summary = "删除发票",
            description = "按发票ID删除发票信息，业务层需校验该发票是否属于当前企业")
    public JsonVO<String> removeInvoice(
            @Parameter(description = "发票ID", required = true, example = "1")
            @PathVariable("invoiceId") Long invoiceId) {
        invoiceService.removeInvoice(invoiceId);
        return JsonVO.success("删除成功");
    }
}
