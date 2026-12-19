package com.zeroone.star.project.j5.shipper.ShipperManageApis.ContactShipperApis;

import com.zeroone.star.project.vo.JsonVO;
import org.springframework.web.bind.annotation.RequestParam;

/**
 * @author 严家星
 * @version 1.0.0
 * @date 2026/11/21
 */
public interface ContactApis {

    /**
     * 删除联系人（逻辑删除）
     *
     * @param contactId 联系人ID
     * @return 处理结果
     */
    JsonVO<String> deleteContact(@RequestParam("contactId") Integer contactId);

}