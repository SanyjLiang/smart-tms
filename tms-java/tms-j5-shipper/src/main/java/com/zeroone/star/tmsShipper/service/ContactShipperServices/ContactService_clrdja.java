package com.zeroone.star.tmsShipper.service.ContactShipperServices;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j5.shipper.clrdja.ContactAddDTO;
import com.zeroone.star.project.dto.j5.shipper.clrdja.ContactDTO;
import com.zeroone.star.project.query.j5.shipper.clrdja.ContactPageQuery;

/**
 * 联系人服务类
 * @author clrdja
 * @date 2026/11/29
 */
public interface ContactService_clrdja {
    /**
     * 查询所有联系人
     * @param pageQuery 分页查询参数
     * @return 联系人列表
     */
    PageDTO<ContactDTO> queryAll(ContactPageQuery pageQuery);

    /**
     * 添加联系人
      * @param contactAddDTO 联系人信息
     * @return 添加结果
     */
    Long addContact(ContactAddDTO contactAddDTO);

    /**
     * 修改联系人
     * @param contactDTO 联系人信息
     * @return 修改结果
     */
    Integer modifyContact(ContactDTO contactDTO);
}
