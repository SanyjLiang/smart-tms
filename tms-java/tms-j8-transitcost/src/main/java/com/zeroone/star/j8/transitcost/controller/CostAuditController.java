package com.zeroone.star.j8.transitcost.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostAuditApproveDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostAuditDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostRelateWaybillDTO;
import com.zeroone.star.j8.transitcost.service.CostAuditService;
import com.zeroone.star.project.j8.transitcost.CostAuditApis;
import com.zeroone.star.project.query.j8.transitcost.CostAuditQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.CostAuditVO;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import java.util.Collections;

/**
 * <p>
 * 费用审核 前端控制器
 * </p>
 * @author 七洛1037
 * @since 2026-11-19
 */
@RestController
@RequestMapping("/cost-audit")
@RequiredArgsConstructor
public class CostAuditController implements CostAuditApis {

    private final CostAuditService costAuditService;

    @Override
    public JsonVO<PageDTO<CostAuditVO>> queryPage(CostAuditQuery query) {
        return JsonVO.success(costAuditService.queryPage(query));
    }

    @Override
    public JsonVO<Long> add(CostAuditDTO dto) {
        return JsonVO.success(costAuditService.add(dto));
    }

    @Override
    public JsonVO<Void> modify(CostAuditDTO dto) {
        costAuditService.modify(dto);
        return JsonVO.success(null);
    }

    @Override
    public JsonVO<Void> remove(Long id) {
        costAuditService.remove(id);
        return JsonVO.success(null);
    }

    @Override
    public JsonVO<Void> approve(CostAuditApproveDTO dto) {
        costAuditService.approve(dto);
        return JsonVO.success(null);
    }

    @Override
    public JsonVO<Void> relateWaybill(CostRelateWaybillDTO dto) {
        costAuditService.relateWaybill(dto);
        return JsonVO.success(null);
    }

    @Override
    public JsonVO<Void> cancelWaybill(CostRelateWaybillDTO dto) {
        costAuditService.cancelWaybill(dto);
        return JsonVO.success(null);
    }
}
