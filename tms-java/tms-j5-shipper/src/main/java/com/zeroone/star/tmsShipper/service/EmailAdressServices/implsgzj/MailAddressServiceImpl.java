package com.zeroone.star.tmsShipper.service.EmailAdressServices.implsgzj;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.query.j5.shipper.sgzj.MailAddressQuery;
import com.zeroone.star.project.vo.j5.shipper.sgzj.GetMailAddressVO;
import com.zeroone.star.tmsShipper.entity.MailAddress_sgzj;
import com.zeroone.star.tmsShipper.mapper.sgzjmapper.MailAddressMapper;
import com.zeroone.star.tmsShipper.service.EmailAdressServices.IMailAddressService_sgzj;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;

import java.util.List;

/**
 * <p>
 * 货主收件地址 服务实现类
 * </p>
 *
 * @author 闪光炸鸡
 * @since 2026-11-21
 */
@Service
public class MailAddressServiceImpl extends ServiceImpl<MailAddressMapper, MailAddress_sgzj> implements IMailAddressService_sgzj {
    @Resource
    private MsMailAddressMapper msMailAddressMapper;

    @Override
    public List<GetMailAddressVO> queryMailAddress(MailAddressQuery query) {
        LambdaQueryWrapper<MailAddress_sgzj> wrapper = new LambdaQueryWrapper<>();
        wrapper.eq(MailAddress_sgzj::getShipperId, query.getShipperId());
        List<MailAddress_sgzj> list = this.list(wrapper);
        return list.stream().map(msMailAddressMapper::entityToGetMailAddressVO).toList();
    }
}
