package com.zeroone.star.tmsShipper.controller.BaseShipperMessageControllers;

import com.zeroone.star.project.dto.j5.shipper.ShipperBatchAuditDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis.BaseShipperMessageApis_kznf;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.IBaseShipperMessageService_kznf;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import lombok.extern.slf4j.Slf4j;
import org.springframework.web.bind.annotation.*;

import java.util.List;

/**
 * <p>
 * 描述：货主管理控制器，提供批量审核、批量删除、导出三个接口。
 * 服务上下文路径为 /shipper.
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
@Slf4j
@RestController
@Tag(name = "货主基础信息")
public class BaseShipperMessageController_kznf implements BaseShipperMessageApis_kznf {

    @Resource
    private IBaseShipperMessageService_kznf baseShipperMessageService;

    /**
     * 批量审核货主，修改审核状态属于幂等操作，使用 PUT
     *
     * @param auditDTO 待审核的货主ID集合、审核状态、审核备注
     * @return 本次实际审核成功的货主数量
     */
    @PutMapping("/audit")
    @Override
    public JsonVO<Integer> auditShippers(@Valid @RequestBody ShipperBatchAuditDTO auditDTO) {
        return JsonVO.success(baseShipperMessageService.auditShippers(auditDTO));
    }

    /**
     * 批量删除货主，使用 DELETE，ID 通过查询参数传递：?shipperIds=1001&shipperIds=1002 或 ?shipperIds=1001,1002
     *
     * @param shipperIds 待删除的货主ID集合
     * @return 本次实际删除的货主数量
     */
    @DeleteMapping("/delete")
    @Override
    public JsonVO<Integer> removeShippers(
            @RequestParam(value = "shipperIds", required = false) List<Long> shipperIds) {
        return JsonVO.success(baseShipperMessageService.removeShippers(shipperIds));
    }

    /**
     * 导出全部货主，使用 GET，不接收任何参数
     *
     * @return Excel 文件在 FastDFS 上的下载地址
     */
    @GetMapping("/export")
    @Override
    public JsonVO<String> exportShippers() {
        try {
            return JsonVO.success(baseShipperMessageService.exportShippers());
        } catch (Exception e) {
            log.error("货主导出失败", e);
            return JsonVO.fail("货主导出失败，请稍后重试");
        }
    }
}