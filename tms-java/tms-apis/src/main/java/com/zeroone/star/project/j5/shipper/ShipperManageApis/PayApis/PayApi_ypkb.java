package com.zeroone.star.project.j5.shipper.ShipperManageApis.PayApis;

import com.zeroone.star.project.dto.j5.shipper.ypkb.NewBankAddDTO;
import com.zeroone.star.project.vo.JsonVO;

public interface PayApi_ypkb {
    /**
     * 添加银行账户
     * @param newBankAddDTO 银行账户信息
     * @return JsonVO 新增结果
     */
    JsonVO<String> add(NewBankAddDTO newBankAddDTO);
}
