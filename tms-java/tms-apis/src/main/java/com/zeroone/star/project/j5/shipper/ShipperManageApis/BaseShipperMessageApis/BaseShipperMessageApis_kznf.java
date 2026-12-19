package com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis;

import com.zeroone.star.project.dto.j5.shipper.ShipperBatchAuditDTO;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;

import java.util.List;

/**
 * <p>
 * 描述：货主管理接口，包含批量审核、批量删除、导出三个功能。
 * 服务上下文路径为 /shipper，故各接口完整路径为 /shipper/{方法路径}。
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
public interface BaseShipperMessageApis_kznf {

    /**
     * 批量审核货主
     * <p>PUT /shipper/audit，请求体为 ShipperBatchAuditDTO</p>
     * <p>仅 audit_status=1（待审核）且未删除的货主会被审核，已审核记录自动跳过</p>
     *
     * @param auditDTO 待审核的货主ID集合、审核状态（2审核通过 3审核驳回）、审核备注
     * @return 本次实际审核成功的货主数量
     */
    @Operation(summary = "批量审核货主",
            description = "审核状态：2审核通过、3审核驳回；仅待审核的货主可被审核，已审核或已删除的记录自动跳过")
    JsonVO<Integer> auditShippers(ShipperBatchAuditDTO auditDTO);

    /**
     * 批量删除货主
     * <p>DELETE /shipper/delete?shipperIds=1001&shipperIds=1002，ID 通过查询参数传递，也支持逗号分隔</p>
     * <p>逻辑删除主表记录，并级联标记联系人、开票信息、收货地址、收付款方式为已删除</p>
     *
     * @param shipperIds 待删除的货主ID集合，不能为空
     * @return 本次实际删除的货主数量
     */
    @Operation(summary = "删除货主",
            description = "批量逻辑删除货主，同时标记其关联的联系人、开票信息、收货地址、收付款方式为已删除")
    JsonVO<Integer> removeShippers(List<Long> shipperIds);

    /**
     * 导出全部货主
     * <p>GET /shipper/export，不接收任何参数，导出全部未删除的货主，不分页</p>
     *
     * @return Excel 文件在 FastDFS 上的下载地址
     */
    @Operation(summary = "导出货主",
            description = "导出全部未删除货主列表 Excel，返回文件下载地址")
    JsonVO<String> exportShippers();
}