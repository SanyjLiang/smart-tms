package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices;

import com.zeroone.star.project.dto.j5.shipper.ShipperBatchAuditDTO;

import java.util.List;

/**
 * <p>
 * 描述：货主批量审核、批量删除、导出业务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
public interface IBaseShipperMessageService_kznf {

    /**
     * 批量审核货主，仅待审核且未删除的货主会被审核
     *
     * @param auditDTO 待审核的货主ID集合、审核状态、审核备注
     * @return 本次实际审核成功的货主数量
     */
    Integer auditShippers(ShipperBatchAuditDTO auditDTO);

    /**
     * 批量逻辑删除货主，并级联处理关联子表
     *
     * @param shipperIdList 待删除的货主ID集合
     * @return 本次实际删除的货主数量
     */
    Integer removeShippers(List<Long> shipperIdList);

    /**
     * 导出全部货主，上传至 FastDFS 并返回下载地址
     *
     * @return Excel 文件下载地址
     */
    String exportShippers();
}