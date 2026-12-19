package com.zeroone.star.project.j5.shipper.ShipperManageApis.PayApis;

import com.zeroone.star.project.dto.j5.shipper.sgzj.ModifyPaymentWayDTO;
import com.zeroone.star.project.vo.JsonVO;
import jakarta.validation.Valid;

import java.util.List;

public interface PayApis {
    /**
     * 删除银行账户
     * @param ids 银行账户ID集合
     * @return 操作结果
     */
    JsonVO<String> removePaymentWay(List<Long> ids);
    /**
     * 修改银行账户
     * @param modifyPaymentWayDTO 银行账户数据
     * @return 操作结果
     */
    JsonVO<String> modifyPaymentWay(@Valid ModifyPaymentWayDTO modifyPaymentWayDTO);
}
