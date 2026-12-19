package com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis;

import com.zeroone.star.project.dto.j5.shipper.mzj.ShipperUpdateDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.GetShipperVO;
import com.zeroone.star.project.vo.j5.shipper.mzj.ShipperDetailVO;

public interface ShipperDetailedMsgApis_mzj {

    /**
     * 获取货主详细信息
     * @param shipperId 货主id
     * @return 返回货主信息
     */
    JsonVO<ShipperDetailVO> getShipperMessage(Long shipperId);
    /**
     * 修改货主信息
     * @param shipperId 货主id
     * @param dto 更新货主信息数据对象
     * @return 更新结果
     */
    JsonVO<String> updateShipperMessage(Long shipperId , ShipperUpdateDTO dto);

}
