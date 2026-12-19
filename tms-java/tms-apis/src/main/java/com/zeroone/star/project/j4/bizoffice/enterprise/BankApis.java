package com.zeroone.star.project.j4.bizoffice.enterprise;

import com.zeroone.star.project.vo.JsonVO;

/**
 * 银行信息接口
 */
public interface BankApis {

    /**
     * 删除银行
     *
     * @param bankId 银行信息ID
     * @return 删除结果
     */
    JsonVO<String> removeBank(Long bankId);
}
