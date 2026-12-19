package com.zeroone.star.j8.transitcost.controller;

import com.zeroone.star.j8.transitcost.service.CostDailyService;
import com.zeroone.star.j8.transitcost.service.ICarCostTabulationService;
import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostDailyConfirmDTO;
import com.zeroone.star.project.dto.j8.transitcost.UpdateFreightDTO;
import com.zeroone.star.project.j8.transitcost.CostDailyApis;
import com.zeroone.star.project.query.j8.transitcost.CostDailyQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyDetailExportVO;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyVO;
import jakarta.annotation.Resource;
import jakarta.servlet.http.HttpServletResponse;
import lombok.SneakyThrows;
import org.springframework.http.HttpHeaders;
import org.springframework.http.MediaType;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import java.io.IOException;
import java.net.URLEncoder;
import java.nio.charset.StandardCharsets;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.Collections;
import java.util.List;

/**
 * <p>
 * 描述：费用日报控制器（条件+分页列表、确认/反确认、导出）
 * 数据校验已在 CostDailyApis 接口上声明，本层只做异常处理。
 * </p>
 * 版权：&copy;01星球
 * 地址：01星球总部
 *
 * @author Featheriwit022, ying
 * @version 1.0.0
 */
@RestController
@RequestMapping("/cost-daily")
@Validated
public class CostDailyController implements CostDailyApis {

    private static final DateTimeFormatter FILE_TIME = DateTimeFormatter.ofPattern("yyyyMMddHHmmss");

    @Resource
    private CostDailyService costDailyService;

    @Resource
    private ICarCostTabulationService carCostTabulationService;

    @Resource
    private ExcelComponent excelComponent;

    @Override
    public JsonVO<PageDTO<CostDailyVO>> queryPage(CostDailyQuery query) {
        try {
            return JsonVO.success(costDailyService.queryPage(query));
        } catch (Exception e) {
            e.printStackTrace();
            return JsonVO.fail(null);
        }
    }

    @Override
    public JsonVO<Void> confirm(CostDailyConfirmDTO dto) {
        try {
            if (costDailyService.confirm(dto)) {
                return JsonVO.success(null);
            }
            return JsonVO.fail(null);
        } catch (Exception e) {
            e.printStackTrace();
            return JsonVO.fail(null);
        }
    }

    @Override
    @SneakyThrows
    public void export(CostDailyQuery query, HttpServletResponse response) {
        List<CostDailyDetailExportVO> data = costDailyService.queryForExport(query);
        // ExcelComponent 对空列表不创建 sheet，会生成损坏的 xlsx；放一条空记录保证表头和 sheet 正常生成
        if (data == null || data.isEmpty()) {
            data = Collections.singletonList(new CostDailyDetailExportVO());
        }
        String fileName = "费用日报" + LocalDateTime.now().format(FILE_TIME) + ".xlsx";
        response.setContentType(MediaType.APPLICATION_OCTET_STREAM_VALUE);
        response.setCharacterEncoding(StandardCharsets.UTF_8.name());
        response.setHeader(HttpHeaders.CONTENT_DISPOSITION, "attachment; filename*=UTF-8''"
                + URLEncoder.encode(fileName, StandardCharsets.UTF_8).replaceAll("\\+", "%20"));
        excelComponent.export("费用日报", response.getOutputStream(), CostDailyDetailExportVO.class, data);
    }

    @Override
    public void exportVehicleFlow(CostDailyQuery query, HttpServletResponse response) {
        List<CostDailyDetailExportVO> list = carCostTabulationService.getVehicleFlowList(query);
        try {
            String fileName = URLEncoder.encode("车辆流水表", StandardCharsets.UTF_8).replaceAll("\\+", "%20");
            response.setContentType("application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");
            response.setCharacterEncoding("utf-8");
            response.setHeader("Content-disposition", "attachment;filename*=utf-8''" + fileName + ".xlsx");
            excelComponent.export("车辆流水表", response.getOutputStream(), CostDailyDetailExportVO.class, list);
        } catch (IOException e) {
            throw new RuntimeException("导出车辆流水表失败", e);
        }
    }

    @Override
    public JsonVO<Void> updateFreight(UpdateFreightDTO dto) {
        costDailyService.updateFreight(dto);
        return JsonVO.success(null);
    }
}