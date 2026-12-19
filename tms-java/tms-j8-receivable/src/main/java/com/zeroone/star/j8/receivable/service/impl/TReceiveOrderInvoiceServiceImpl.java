package com.zeroone.star.j8.receivable.service.impl;

import cn.hutool.core.bean.BeanUtil;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j8.receivable.entity.TReceiveOrder;
import com.zeroone.star.j8.receivable.entity.TReceiveOrderInvoice;
import com.zeroone.star.j8.receivable.exception.ReceivableException;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderInvoiceMapper;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderMapper;
import com.zeroone.star.j8.receivable.service.ITReceiveOrderInvoiceService;
import com.zeroone.star.project.dto.j8.receivable.InvoiceModifyDTO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.math.RoundingMode;
import java.time.LocalDateTime;
import java.util.Objects;

/**
 * <p>
 * 收款单-开票信息 服务实现类
 * </p>
 *
 * @author wumeng
 * @since 2026-11-25
 */
@Service
public class TReceiveOrderInvoiceServiceImpl
        extends ServiceImpl<TReceiveOrderInvoiceMapper, TReceiveOrderInvoice>
        implements ITReceiveOrderInvoiceService {

    @Resource
    private TReceiveOrderMapper tReceiveOrderMapper;

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void modify(InvoiceModifyDTO dto) {
        // 1. 开票信息必须存在
        TReceiveOrderInvoice invoice = getById(dto.getReceiveOrderInvoiceId());
        if (invoice == null) {
            throw new ReceivableException("开票信息不存在");
        }

        // 2. 所属收款单必须存在且未作废
        TReceiveOrder order = tReceiveOrderMapper.selectById(invoice.getReceiveOrderId());
        if (order == null || Boolean.TRUE.equals(order.getDeletedFlag())) {
            throw new ReceivableException("收款单不存在或已作废");
        }

        // 3. 金额必须大于 0
        BigDecimal amount = dto.getInvoiceAmount();
        if (amount == null || amount.compareTo(BigDecimal.ZERO) <= 0) {
            throw new ReceivableException("开票金额必须大于0");
        }
        amount = amount.setScale(4, RoundingMode.HALF_UP);

        // 4. 同一收款单可能拆多张票，已开票金额合计不能超过应收总额
        BigDecimal others = lambdaQuery()
                .eq(TReceiveOrderInvoice::getReceiveOrderId, invoice.getReceiveOrderId())
                .ne(TReceiveOrderInvoice::getReceiveOrderInvoiceId, invoice.getReceiveOrderInvoiceId())
                .list()
                .stream()
                .map(TReceiveOrderInvoice::getInvoiceAmount)
                .filter(Objects::nonNull)
                .reduce(BigDecimal.ZERO, BigDecimal::add);
        if (others.add(amount).compareTo(order.getTotalAmount()) > 0) {
            throw new ReceivableException("开票金额合计不能超过应收总额");
        }

        // 5. 已开票的单子只允许改抬头、税号、备注，金额不许动
        if (!Integer.valueOf(1).equals(order.getInvoiceStatus())
                && amount.compareTo(invoice.getInvoiceAmount()) != 0) {
            throw new ReceivableException("已开票的收款单不允许修改开票金额");
        }

        // 6. 只更新开票信息表，不动 invoice_status 和 total_amount
        TReceiveOrderInvoice update = BeanUtil.copyProperties(dto, TReceiveOrderInvoice.class);
        update.setInvoiceAmount(amount);
        update.setInvoiceRemark(dto.getRemark());
        update.setUpdateTime(LocalDateTime.now());
        updateById(update);
    }
}
