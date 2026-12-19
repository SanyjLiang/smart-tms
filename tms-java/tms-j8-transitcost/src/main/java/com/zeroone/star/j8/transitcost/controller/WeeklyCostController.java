package com.zeroone.star.j8.transitcost.controller;

import com.zeroone.star.j8.transitcost.service.IWeeklyCostService;
import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.j8.transitcost.IWeeklyCostApi;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j8.transitcost.WeeklyCostQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.WeeklyCostDetailVO;
import com.zeroone.star.project.vo.j8.transitcost.WeeklyCostVO;
import jakarta.servlet.http.HttpServletResponse;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import jakarta.annotation.Resource;
import java.io.IOException;
import java.net.URLEncoder;
import java.nio.charset.StandardCharsets;
import java.util.Collections;
import java.util.List;

/**
 * <p>
 * 描述：费用周报表控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j8
 * @version 1.0.0
 */
@RestController
@RequestMapping("/transit-cost/weekly-report")
public class WeeklyCostController implements IWeeklyCostApi {

    @Resource
    private IWeeklyCostService weeklyCostService;

    @Resource
    private ExcelComponent excelComponent;

    @Override
    public JsonVO<PageDTO<WeeklyCostVO>> queryPage(WeeklyCostQuery query) {
        return JsonVO.success(weeklyCostService.queryPage(query));
    }

    @Override
    public void export(WeeklyCostQuery query, HttpServletResponse response) {
        List<WeeklyCostVO> list = weeklyCostService.queryAll(query);
        try {
            String fileName = URLEncoder.encode("费用周报", StandardCharsets.UTF_8).replaceAll("\\+", "%20");
            response.setContentType("application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");
            response.setCharacterEncoding("utf-8");
            response.setHeader("Content-disposition", "attachment;filename*=utf-8''" + fileName + ".xlsx");
            excelComponent.export("费用周报", response.getOutputStream(), WeeklyCostVO.class, list);
        } catch (IOException e) {
            throw new RuntimeException("导出费用周报失败", e);
        }
    }

    @Override
    public JsonVO<List<WeeklyCostDetailVO>> queryDetail(WeeklyCostQuery query) {
        return JsonVO.success(weeklyCostService.queryDetail(query));
    }

    @Override
    public void exportDetail(WeeklyCostQuery query, HttpServletResponse response) {
        List<WeeklyCostDetailVO> list = weeklyCostService.queryDetail(query);
        try {
            String fileName = URLEncoder.encode("费用明细", StandardCharsets.UTF_8).replaceAll("\\+", "%20");
            response.setContentType("application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");
            response.setCharacterEncoding("utf-8");
            response.setHeader("Content-disposition", "attachment;filename*=utf-8''" + fileName + ".xlsx");
            excelComponent.export("费用明细", response.getOutputStream(), WeeklyCostDetailVO.class, list);
        } catch (IOException e) {
            throw new RuntimeException("导出费用明细失败", e);
        }
    }
}
