package com.zeroone.star.tmsShipper.service.TraceReviewServices;

import com.zeroone.star.project.dto.j5.shipper.ypkb.NewAddressAddDTO;
import com.zeroone.star.project.vo.j5.shipper.ypkb.MailAddressVO;

import java.util.List;

/**
 * 邮寄信息业务接口
 * @author j5-ypkb
 * @version 1.0.0
 */
public interface TraceReviewService_ypkb {

    /**
     * 新增邮寄信息
      * @param newAddressAddDTO 新地址信息
     * @return true 新增成功
     */
    boolean addMailAddress(NewAddressAddDTO newAddressAddDTO);

    /**
     * 根据货主ID查询邮寄信息列表
     * @param shipperId 货主ID
     * @return 邮寄信息列表；无数据返回空集合，不返回 null
     */
    List<MailAddressVO> queryListByShipperId(Long shipperId);
}
