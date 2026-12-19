package com.zeroone.star.tmsShipper.service.PayServices;

import com.zeroone.star.project.dto.j5.shipper.ypkb.NewBankAddDTO;

/**
 * 银行账户业务接口
 * @author j5-ypkb
 * @version 1.0.0
 */
public interface PayService_ypkb {

    /**
     * 新增银行账户
     * @param newBankAddDTO 银行账户信息
     * @return true 新增成功
     */
    boolean addBankAccount(NewBankAddDTO newBankAddDTO);
}