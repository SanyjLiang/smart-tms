package com.zeroone.star.oilcard.controller;

import com.zeroone.star.project.dto.j7.oil.oilm.SlaveOilCardImportDTO;
import com.zeroone.star.project.j7.oil.oilm.OilCardExcelApis;
import com.zeroone.star.project.query.j7.oil.oilm.OilCardExportQuery;
import com.zeroone.star.oilcard.service.impl.OilCardExcelService;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.servlet.http.HttpServletResponse;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.dao.DataAccessException;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.ModelAttribute;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestPart;
import org.springframework.web.bind.annotation.RestController;
import org.springframework.web.multipart.MultipartFile;
import org.springframework.web.multipart.support.MissingServletRequestPartException;
import org.springframework.web.server.ResponseStatusException;

import java.io.IOException;

@RestController
@RequiredArgsConstructor
@RequestMapping("/oil/card")
@Tag(name = "油卡管理 · 导入导出")
public class OilCardExcelController implements OilCardExcelApis {

    private static final String XLSX = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";
    private final OilCardExcelService service;

    @Override
    @GetMapping(value = "/export", produces = XLSX)
    @Operation(summary = "按条件导出油卡")
    public void exportOilCards(@Valid @ParameterObject @ModelAttribute OilCardExportQuery query,
                               HttpServletResponse response) throws IOException {
        service.exportCards(query, false, response);
    }

    @Override
    @GetMapping(value = "/master/export", produces = XLSX)
    @Operation(summary = "导出主卡及金额汇总")
    public void exportMasterOilCards(@Valid @ParameterObject @ModelAttribute OilCardExportQuery query,
                                     HttpServletResponse response) throws IOException {
        service.exportCards(query, true, response);
    }

    @Override
    @PostMapping(value = "/slave/excel/import", consumes = MediaType.MULTIPART_FORM_DATA_VALUE)
    @Operation(summary = "导入副卡", description = "使用油卡副卡 Excel 模板上传 uploadFile，同时传入 fuelType。返回成功导入的副卡数。")
    public JsonVO<Integer> importSlaveOilCards(@Valid @ModelAttribute SlaveOilCardImportDTO options,
                                             @RequestPart("uploadFile") MultipartFile uploadFile) {
        return JsonVO.success(service.importSlaveCards(options.getFuelType(), uploadFile));
    }

    @ExceptionHandler(ResponseStatusException.class)
    public ResponseEntity<JsonVO<Void>> handleRequestError(ResponseStatusException exception) {
        return error(exception.getStatusCode().value(), exception.getReason());
    }

    @ExceptionHandler(MissingServletRequestPartException.class)
    public ResponseEntity<JsonVO<Void>> handleMissingFile() {
        return error(400, "请上传 uploadFile");
    }

    @ExceptionHandler(DataAccessException.class)
    public ResponseEntity<JsonVO<Void>> handleDatabaseError() {
        return error(500, "油卡数据操作失败，请稍后重试");
    }

    private static ResponseEntity<JsonVO<Void>> error(int status, String message) {
        return ResponseEntity.status(status).contentType(MediaType.APPLICATION_JSON)
                .body(JsonVO.create(null, status, message));
    }
}
