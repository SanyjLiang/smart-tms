package com.zeroone.star.tmsShipper.service.TraceReviewServices.impl_ypkb;

import com.zeroone.star.project.dto.j5.shipper.ypkb.NewAddressAddDTO;
import com.zeroone.star.project.vo.j5.shipper.ypkb.MailAddressVO;
import org.springframework.util.StringUtils;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.zeroone.star.tmsShipper.entity.ypkb.MailAddress;
import com.zeroone.star.tmsShipper.mapper.ypkb.MailAddressMapper_ypkb;
import com.zeroone.star.tmsShipper.service.TraceReviewServices.TraceReviewService_ypkb;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.ArrayList;
import java.util.List;

@Service
@RequiredArgsConstructor
@Slf4j
public class TraceReviewServiceImpl_ypkb implements TraceReviewService_ypkb {

    // 邮寄地址 Mapper，构造器注入
    private final MailAddressMapper_ypkb mailAddressMapper;

    /**
     * 新增邮寄信息
     * @param newAddressAddDTO 新地址信息
     * @return 是否新增成功
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public boolean addMailAddress(NewAddressAddDTO newAddressAddDTO) {
        // 获取货主ID
        Long shipperId = newAddressAddDTO.getShipperId();
        // 获取收件人姓名
        String person = trim(newAddressAddDTO.getReceivePerson());
        // 获取收件人手机号
        String phone = trim(newAddressAddDTO.getReceivePersonPhone());

        // 对传入的收件人地址进行查重，保证货主的收件人地址不重复
        long exists = mailAddressMapper.selectCount(Wrappers.<MailAddress>lambdaQuery()
                .eq(MailAddress::getShipperId, shipperId)
                .eq(MailAddress::getReceivePerson, person)
                .eq(MailAddress::getReceivePersonPhone, phone));
        if (exists > 0) {
            throw new IllegalStateException("该收件人地址已存在，请勿重复添加");
        }
        // 判断是否为默认地址，0 表示不是默认地址，1 表示是默认地址
        int defaultFlag = parseFlag(newAddressAddDTO.getDefaultFlag());

        if (defaultFlag == 1) {
            // 如果当前要插入的是默认地址，先把该货主名下的其他默认地址更新为 0
            int cleared = mailAddressMapper.update(null, Wrappers.<MailAddress>lambdaUpdate()
                    .eq(MailAddress::getShipperId, shipperId)   // 当前货主
                    .eq(MailAddress::getDefaultFlag, 1)     // 原本为默认地址
                    .set(MailAddress::getDefaultFlag, 0));      // 更新为非默认
            log.info("新增邮寄信息：货主[{}] 原默认地址 [{}] 条已置为非默认", shipperId, cleared);
        }
        // 创建邮寄信息实体对象并设置属性
        MailAddress entity = new MailAddress();
        // 设置货主ID
        entity.setShipperId(shipperId);
        // 设置收件人姓名
        entity.setReceivePerson(person);
        // 设置收件人手机号
        entity.setReceivePersonPhone(phone);
        // 设置收件人地址-省
        entity.setReceiveProvinceName(trim(newAddressAddDTO.getReceiveProvinceName()));
        // 设置收件人地址-市
        entity.setReceiveCityName(trim(newAddressAddDTO.getReceiveCityName()));
        // 设置收件人地址-区
        entity.setReceiveDistrictName(trim(newAddressAddDTO.getReceiveDistrictName()));
        // 设置收件人详细地址
        entity.setReceiveAddress(trim(newAddressAddDTO.getReceiveAddress()));
        // 设置是否为默认地址
        entity.setDefaultFlag(defaultFlag);
        // 将封装好的实体类 entity 写入数据库，返回受影响的行数
        int result = mailAddressMapper.insert(entity);
        // 受影响的行数大于0，表示插入成功
        return result > 0;
    }

    /**
     * 根据货主ID查询邮寄信息列表
     * @param shipperId 货主ID
     * @return 邮寄信息列表
     */
    @Override
    public List<MailAddressVO> queryListByShipperId(Long shipperId) {
        // 将货主 ID 转换为 Long 类型
        Long id = shipperId;
        // 根据货主ID查询邮寄信息列表
        List<MailAddress> entities = mailAddressMapper.selectList(Wrappers.<MailAddress>lambdaQuery()
                .eq(MailAddress::getShipperId, id)          // 货主ID
                .orderByDesc(MailAddress::getDefaultFlag)   // 默认地址降序
                .orderByDesc(MailAddress::getCreateTime));  // 创建时间降序
        // 创建结果列表
        List<MailAddressVO> result = new ArrayList<>(entities.size());
        // 遍历实体列表，将每个实体转换为 VO 并添加到结果列表中
        for (MailAddress entity : entities) {
            result.add(toVO(entity));
        }
        return result;
    }

    // 将实体类转换为 VO
    private static MailAddressVO toVO(MailAddress entity) {
        // 创建 VO 对象并设置属性
        MailAddressVO vo = new MailAddressVO();
        // 设置货主ID
        vo.setMailAddressId(entity.getMailAddressId());
        // 设置收件人姓名
        vo.setReceivePerson(entity.getReceivePerson());
        // 设置收件人手机号
        vo.setReceivePersonPhone(entity.getReceivePersonPhone());
        // 设置是否为默认地址
        vo.setDefaultFlag(entity.getDefaultFlag() == null ? 0 : entity.getDefaultFlag());
        // 设置收件人地址-省
        vo.setReceiveProvinceName(entity.getReceiveProvinceName());
        // 设置收件人地址-市
        vo.setReceiveCityName(entity.getReceiveCityName());
        // 设置收件人地址-区
        vo.setReceiveDistrictName(entity.getReceiveDistrictName());
        // 设置收件人详细地址
        vo.setReceiveAddress(entity.getReceiveAddress());
        return vo;
    }

    /**
     * 去首尾空格
     * @param str 需要去首尾空格的字符串
     * @return 去首尾空格后的字符串
     */
    private static String trim(String str) {
        return str == null ? null : str.trim();
    }

    /**
     * 判断是否为默认地址
     * @param value 是否默认地址，0 或 1
     * @return 是否默认地址，0 或 1，0 表示不是默认地址，1 表示是默认地址
     */
    private static int parseFlag(String value) {
        // 如果为空，默认返回 0
        if (!StringUtils.hasText(value)) {
            return 0;
        }
        String v = value.trim();
        // 如果不是 0 或 1，则抛出异常
        if (!"0".equals(v) && !"1".equals(v)) {
            throw new IllegalArgumentException("默认地址只能传 0 或 1");
        }
        return Integer.parseInt(v);
    }
}
