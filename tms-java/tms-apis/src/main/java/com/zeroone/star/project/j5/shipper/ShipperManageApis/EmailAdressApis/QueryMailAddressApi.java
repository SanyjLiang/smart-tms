package com.zeroone.star.project.j5.shipper.ShipperManageApis.EmailAdressApis;

import com.zeroone.star.project.query.j5.shipper.sgzj.MailAddressQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.sgzj.GetMailAddressVO;
import jakarta.validation.Valid;

import java.util.List;

public interface QueryMailAddressApi {
    /**
     * 获取邮寄信息列表
     * @param query 查询条件，货主ID必填
     * @return 邮寄地址列表
     */
    JsonVO<List<GetMailAddressVO>> queryMailAddress(@Valid MailAddressQuery query);
}
