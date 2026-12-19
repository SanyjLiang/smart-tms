package com.zeroone.star.project.j5.shipper.ShipperManageApis.ContactShipperApis;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j5.shipper.clrdja.ContactAddDTO;
import com.zeroone.star.project.dto.j5.shipper.clrdja.ContactDTO;
import com.zeroone.star.project.query.PageQuery;
import com.zeroone.star.project.query.j5.shipper.clrdja.ContactPageQuery;
import com.zeroone.star.project.query.j5.shipper.clrdja.ContactQuery;
import com.zeroone.star.project.vo.JsonVO;

public interface ContectShipperApis_clrdja {
    /**
     * 联系人新增a
     * @param addDto 新增数据
     * @return 新增结果
     */
    JsonVO<Long> addContact(ContactAddDTO addDto);
    /**
     * 联系人分页查询
      * @param pageQuery 查询条件
     * @return 查询结果
     */
    JsonVO<PageDTO<ContactDTO>> queryAll(ContactPageQuery pageQuery);
    /**
     * 联系人修改
     * @param dto 修改数据
     * @return 修改结果
     */
    JsonVO<String> modifyContact(ContactDTO dto);
}
