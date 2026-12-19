package com.zeroone.star.project.j5.shipper.ShipperManageApis.PayApis;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j5.shipper.jia.OaBankQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.jia.OaBankVO;

/**
 * <p>描述：收付款信息接口</p>
 */
public interface PayApis_jia {

    /**
     *  获取银行账户列表
     *
     * @param query 分页及关键词查询条件
     * @return 银行账户分页列表
     */
    JsonVO<PageDTO<OaBankVO>> getBankAccountList(OaBankQuery query);
}
