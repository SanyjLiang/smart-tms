package com.zeroone.star.j8.receivable.controller;

import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.j8.receivable.constant.SubmitSettlementConstants;
import com.zeroone.star.j8.receivable.excel.SubmitSettlementExcelRow;
import com.zeroone.star.j8.receivable.exception.BusinessException;
import com.zeroone.star.j8.receivable.service.ITSubmitSettlementService;
import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.dto.j8.receivable.SubmitAndInvoiceDTO;
import com.zeroone.star.project.dto.j8.receivable.SubmitSettlementDTO;
import com.zeroone.star.project.j8.receivable.SubmitSettlementApis;
import com.zeroone.star.project.query.j8.receivable.SubmitSettlementQuery;
import com.zeroone.star.project.vo.JsonVO;
import jakarta.servlet.http.HttpServletResponse;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import java.io.IOException;
import java.net.URLEncoder;
import java.nio.charset.StandardCharsets;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.List;

/**
 * <p>
 * 描述：提交核算 控制器
 * </p>
 * <p>参数校验在 Api 层与 DTO 上，这里只调用 Service，并把业务异常转成 9999</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
@Slf4j
@RestController
@RequestMapping("/submit-settlement")
@RequiredArgsConstructor
public class SubmitSettlementController implements SubmitSettlementApis {

    private static final String EXCEL_CONTENT_TYPE =
            "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";

    private final ITSubmitSettlementService submitSettlementService;

    private final ExcelComponent excelComponent;

    private final ObjectMapper objectMapper;

    @Override
    public JsonVO<Void> submit(SubmitSettlementDTO dto) {
        try {
            submitSettlementService.submit(dto);
            return JsonVO.success(null);
        } catch (BusinessException e) {
            log.warn("提交核算失败：{}", e.getMessage());
            return JsonVO.fail(e.getMessage());
        }
    }

    @Override
    public JsonVO<Void> submitAndInvoice(SubmitAndInvoiceDTO dto) {
        try {
            submitSettlementService.submitAndInvoice(dto);
            return JsonVO.success(null);
        } catch (BusinessException e) {
            log.warn("提交核算并开票失败：{}", e.getMessage());
            return JsonVO.fail(e.getMessage());
        }
    }

    @Override
    public void export(SubmitSettlementQuery query, HttpServletResponse response) {
        List<SubmitSettlementExcelRow> rows;
        try {
            rows = submitSettlementService.listExportRows(query);
        } catch (BusinessException e) {
            log.warn("导出待提交核算运单失败：{}", e.getMessage());
            writeJsonFail(response, e.getMessage());
            return;
        }
        String fileName = SubmitSettlementConstants.EXPORT_FILE_PREFIX
                + LocalDateTime.now().format(DateTimeFormatter.ofPattern(
                SubmitSettlementConstants.EXPORT_FILE_TIME_PATTERN))
                + SubmitSettlementConstants.EXPORT_FILE_SUFFIX;
        response.setContentType(EXCEL_CONTENT_TYPE);
        response.setCharacterEncoding(StandardCharsets.UTF_8.name());
        response.setHeader("Content-Disposition", "attachment; filename="
                + URLEncoder.encode(fileName, StandardCharsets.UTF_8));
        try {
            excelComponent.export(SubmitSettlementConstants.EXPORT_SHEET_NAME,
                    response.getOutputStream(), SubmitSettlementExcelRow.class, rows);
        } catch (IOException e) {
            log.error("写出导出文件失败", e);
            throw new BusinessException("导出文件写出失败：" + e.getMessage());
        }
    }

    /**
     * 导出接口是文件流，出错时回写成 JSON，前端仍能读到 9999 与提示
     */
    private void writeJsonFail(HttpServletResponse response, String message) {
        response.setContentType(MediaType.APPLICATION_JSON_VALUE);
        response.setCharacterEncoding(StandardCharsets.UTF_8.name());
        try {
            response.getWriter().write(objectMapper.writeValueAsString(JsonVO.fail(message)));
        } catch (IOException e) {
            log.error("回写导出异常信息失败", e);
        }
    }
}