package com.zeroone.star.tmsShipper.service.PayServices.impl_ypkb;

import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.zeroone.star.project.dto.j5.shipper.ypkb.NewBankAddDTO;
import com.zeroone.star.tmsShipper.entity.ypkb.PaymentWay;
import com.zeroone.star.tmsShipper.mapper.ypkb.PaymentWayMapper_ypkb;
import com.zeroone.star.tmsShipper.service.PayServices.PayService_ypkb;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

@Service
@RequiredArgsConstructor
public class PayServiceImpl_ypkb implements PayService_ypkb {
    // 收付款方式 Mapper ,构造器注入
    private final PaymentWayMapper_ypkb paymentWayMapper;

    @Override
    @Transactional(rollbackFor = Exception.class)
    public boolean addBankAccount(NewBankAddDTO newBankAddDTO) {
        // 获取货主ID
        Long shipperId = newBankAddDTO.getShipperId();
        // 获取银行账号，调用 trim 去首尾空格
        String accountNumber = trim(newBankAddDTO.getAccountNumber());

        // 对传入的银行账户进行查重，保证货主的卡号不重复
        long exists = paymentWayMapper.selectCount(Wrappers.<PaymentWay>lambdaQuery()
                .eq(PaymentWay::getShipperId, shipperId)
                .eq(PaymentWay::getAccountNumber, accountNumber));
        if (exists > 0) {
            throw new IllegalArgumentException("银行账户已存在，请勿重复添加");
        }

        // 创建货主支付方式的实体类对象
        PaymentWay entity = new PaymentWay();
        // 设置货主ID
        entity.setShipperId(shipperId);
        // 设置银行账号
        entity.setAccountNumber(accountNumber);
        // 设置银行名称
        entity.setBankName(trim(newBankAddDTO.getBankName()));
        // 设置银行支行名称
        entity.setBankBranchName(trim(newBankAddDTO.getBankBranchName()));
        // 设置账户名称
        entity.setAccountName(trim(newBankAddDTO.getAccountName()));
        // 设置收付款方式
        entity.setPaymentType(parseInt(newBankAddDTO.getPaymentType(), "收付款方式"));
        // 设置是否公户
        entity.setPublicAccountFlag(parseInt(newBankAddDTO.getPublicAccountFlag(), "是否公户"));
        // 设置收款二维码
        entity.setReceiveImage(trim(newBankAddDTO.getReceiveImage()));
        // 设置附件
        entity.setAttachment(trim(newBankAddDTO.getAttachment()));
        // 将封装好的实体类 entity 写入数据库，返回受影响的行数
        int result = paymentWayMapper.insert(entity);
        // 受影响的行数大于0，表示插入成功
        return result > 0;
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
     * 将 value 转换为 Integer 并返回
     * @param value
     * @param fieldName
     * @return
     */
    private static Integer parseInt(String value, String fieldName) {
        // 判断 value 是否为空，空格或空串
        if (!StringUtils.hasText(value)) {
            return null;
        }
        // 去首尾空格后将 value 转换为 Integer 并返回
        try {
            return Integer.valueOf(value.trim());
        } catch (NumberFormatException e) {
            throw new IllegalArgumentException(fieldName + "格式错误，请输入数字");
        }
    }
}



