package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.j5.shipper.aoyu.AssignCustomerDTO;
import com.zeroone.star.tmsShipper.entity.ShipperPrincipal;

/**
 * <p>
 * 货主负责人业务服务接口
 * </p>
 *
 * @author ayou
 * @since 2026-11-24
 */
public interface IShipperPrincipalService extends IService<ShipperPrincipal> {
    /**
     * 分配客服负责人（支持批量）
     *
     * @param dto 分配参数
     * @return 成功更新的货主数量
     */
    Long assignCustomerService(AssignCustomerDTO dto);
}