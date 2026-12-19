package com.zeroone.star.tmsShipper.service.EmailAdressServices;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.query.j5.shipper.sgzj.MailAddressQuery;
import com.zeroone.star.project.vo.j5.shipper.sgzj.GetMailAddressVO;
import com.zeroone.star.tmsShipper.entity.MailAddress_sgzj;

import java.util.List;

/**
 * <p>
 * 货主收件地址 服务类
 * </p>
 *
 * @author 闪光炸鸡
 * @since 2026-11-21
 */
public interface IMailAddressService_sgzj extends IService<MailAddress_sgzj> {
    /**
     * 查询邮寄信息列表
     * @param query 查询条件，货主ID必填
     * @return 邮寄地址列表
     */
    List<GetMailAddressVO> queryMailAddress(MailAddressQuery query);
}
