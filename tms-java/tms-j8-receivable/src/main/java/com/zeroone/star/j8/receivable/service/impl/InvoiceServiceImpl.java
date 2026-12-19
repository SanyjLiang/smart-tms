package com.zeroone.star.j8.receivable.service.impl;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j8.receivable.entity.ReceiveOrderDO;
import com.zeroone.star.j8.receivable.entity.ReceiveOrderInvoiceDO;
import com.zeroone.star.j8.receivable.mapper.ReceiveOrderInvoiceMapper;
import com.zeroone.star.j8.receivable.mapper.ReceiveOrderMapper;
import com.zeroone.star.j8.receivable.service.IInvoiceService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceApplyDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceModifyDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceVoidDTO;
import com.zeroone.star.project.query.j8.receivable.InvoiceQuery;
import com.zeroone.star.project.vo.j8.receivable.InvoiceVO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

/**
 * <p>
 * 描述：开票业务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Java组
 * @version 1.0.0
 */
@Service
public class InvoiceServiceImpl extends ServiceImpl<ReceiveOrderInvoiceMapper, ReceiveOrderInvoiceDO>
        implements IInvoiceService {

    /** 收款单开票状态：未开票 */
    private static final int ORDER_INVOICE_STATUS_NONE = 1;
    /** 收款单开票状态：已开票 */
    private static final int ORDER_INVOICE_STATUS_DONE = 2;
    /** 收款单核算状态：已核算（核算 → 开票 → 核销 的顺序校验用） */
    private static final int ORDER_CHECK_STATUS_CONFIRMED = 2;
    /** 开票记录状态：正常 */
    private static final int INVOICE_STATUS_NORMAL = 1;
    /** 开票记录状态：已作废 */
    private static final int INVOICE_STATUS_VOID = 2;
    /** 金额比对容差（元） */
    private static final BigDecimal AMOUNT_TOLERANCE = new BigDecimal("0.01");
    /** 分页上限 */
    private static final long MAX_PAGE_SIZE = 100L;

    @Resource
    private ReceiveOrderMapper receiveOrderMapper;

    @Resource
    private UserHolder userHolder;

    @Override
    public PageDTO<InvoiceVO> listInvoicePage(InvoiceQuery query) {
        long pageIndex = query.getPageIndex() <= 0 ? 1L : query.getPageIndex();
        long pageSize = query.getPageSize() <= 0 ? 10L : Math.min(query.getPageSize(), MAX_PAGE_SIZE);

        Page<InvoiceVO> page = new Page<>(pageIndex, pageSize);
        Page<InvoiceVO> result = (Page<InvoiceVO>) baseMapper.selectInvoicePage(page, query);
        return PageDTO.create(result);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void applyInvoice(InvoiceApplyDTO dto) {
        List<Long> orderIds = dto.getReceiveOrderIds();
        if (orderIds == null || orderIds.isEmpty()) {
            throw new IllegalArgumentException("请选择要开票的收款单");
        }

        // 去重，避免同一收款单重复开票
        Set<Long> distinctIds = new HashSet<>(orderIds);
        List<ReceiveOrderDO> orders = receiveOrderMapper.selectBatchIds(distinctIds);
        if (orders.size() != distinctIds.size()) {
            throw new IllegalArgumentException("部分收款单不存在或已被删除");
        }

        BigDecimal totalAmount = BigDecimal.ZERO;
        for (ReceiveOrderDO order : orders) {
            if (order.getDeletedFlag() != null && order.getDeletedFlag() == 1) {
                throw new IllegalArgumentException("收款单 " + order.getReceiveOrderNumber() + " 已删除，不能开票");
            }
            if (order.getMakeInvoiceFlag() == null || order.getMakeInvoiceFlag() != 1) {
                throw new IllegalArgumentException("收款单 " + order.getReceiveOrderNumber() + " 无需开票");
            }
            // 流程顺序校验：核算 → 开票，未核算的收款单不允许开票
            if (order.getCheckStatus() == null || order.getCheckStatus() != ORDER_CHECK_STATUS_CONFIRMED) {
                throw new IllegalArgumentException("收款单 " + order.getReceiveOrderNumber() + " 尚未核算，不能开票");
            }
            if (order.getInvoiceStatus() != null && order.getInvoiceStatus() == ORDER_INVOICE_STATUS_DONE) {
                throw new IllegalArgumentException("收款单 " + order.getReceiveOrderNumber() + " 已开票，请勿重复开票");
            }
            totalAmount = totalAmount.add(order.getTotalAmount() == null ? BigDecimal.ZERO : order.getTotalAmount());
        }

        // 开票金额必须与所选收款单金额合计一致（容差 0.01 元），防止金额录错
        BigDecimal invoiceAmount = dto.getInvoiceAmount() == null ? BigDecimal.ZERO : dto.getInvoiceAmount();
        if (invoiceAmount.subtract(totalAmount).abs().compareTo(AMOUNT_TOLERANCE) > 0) {
            throw new IllegalArgumentException(
                    "开票金额与收款单金额合计不一致，合计应为 " + totalAmount.stripTrailingZeros().toPlainString());
        }

        LocalDateTime now = LocalDateTime.now();
        UserDTO currentUser = currentUser();
        Long userId = parseUserId(currentUser);
        String userName = currentUser == null ? null : currentUser.getUsername();

        for (ReceiveOrderDO order : orders) {
            ReceiveOrderInvoiceDO invoice = new ReceiveOrderInvoiceDO();
            invoice.setReceiveOrderId(order.getReceiveOrderId());
            invoice.setInvoiceType(dto.getInvoiceType());
            invoice.setInvoiceKindType(dto.getInvoiceKindType());
            invoice.setInvoiceAmount(order.getTotalAmount());
            invoice.setInvoiceName(dto.getInvoiceName());
            invoice.setInvoiceNo(dto.getInvoiceNo());
            invoice.setInvoicePhone(dto.getInvoicePhone());
            invoice.setInvoiceBankName(dto.getInvoiceBankName());
            invoice.setInvoiceBankNo(dto.getInvoiceBankNo());
            invoice.setInvoiceAddress(dto.getInvoiceAddress());
            invoice.setCourierNumber(dto.getCourierNumber());
            invoice.setInvoiceAttachment(dto.getAttachment());
            invoice.setInvoiceStatus(INVOICE_STATUS_NORMAL);
            invoice.setInvoiceUserId(userId);
            invoice.setInvoiceUserName(userName);
            invoice.setInvoiceTime(now);
            invoice.setCreateTime(now);
            invoice.setUpdateTime(now);
            baseMapper.insert(invoice);
        }

        // 回写收款单开票状态为已开票
        receiveOrderMapper.updateInvoiceStatusByIds(distinctIds, ORDER_INVOICE_STATUS_DONE);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void voidInvoice(InvoiceVoidDTO dto) {
        List<Long> ids = dto.getIds();
        if (ids == null || ids.isEmpty()) {
            throw new IllegalArgumentException("请选择要作废的开票申请");
        }
        if (dto.getReason() == null || dto.getReason().trim().isEmpty()) {
            throw new IllegalArgumentException("作废原因不能为空");
        }

        List<ReceiveOrderInvoiceDO> invoices = baseMapper.selectBatchIds(ids);
        if (invoices.size() != ids.size()) {
            throw new IllegalArgumentException("部分开票记录不存在");
        }

        Set<Long> orderIds = new HashSet<>();
        for (ReceiveOrderInvoiceDO invoice : invoices) {
            if (invoice.getInvoiceStatus() != null && invoice.getInvoiceStatus() == INVOICE_STATUS_VOID) {
                throw new IllegalArgumentException("开票记录 " + invoice.getReceiveOrderInvoiceId() + " 已作废，请勿重复操作");
            }
            orderIds.add(invoice.getReceiveOrderId());
        }

        UserDTO currentUser = currentUser();
        baseMapper.voidByIds(ids, dto.getReason().trim(), parseUserId(currentUser),
                currentUser == null ? null : currentUser.getUsername());

        // 作废后收款单回到未开票状态，可重新申请开票
        receiveOrderMapper.updateInvoiceStatusByIds(orderIds, ORDER_INVOICE_STATUS_NONE);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void modifyInvoice(InvoiceModifyDTO dto) {
        ReceiveOrderInvoiceDO exists = baseMapper.selectById(dto.getReceiveOrderInvoiceId());
        if (exists == null) {
            throw new IllegalArgumentException("开票记录不存在");
        }
        if (exists.getInvoiceStatus() != null && exists.getInvoiceStatus() == INVOICE_STATUS_VOID) {
            throw new IllegalArgumentException("已作废的开票记录不允许修改");
        }
        if (dto.getInvoiceAmount() == null || dto.getInvoiceAmount().compareTo(BigDecimal.ZERO) <= 0) {
            throw new IllegalArgumentException("开票金额必须大于 0");
        }

        ReceiveOrderInvoiceDO update = new ReceiveOrderInvoiceDO();
        update.setReceiveOrderInvoiceId(dto.getReceiveOrderInvoiceId());
        update.setInvoiceName(dto.getInvoiceName());
        update.setInvoiceNo(dto.getInvoiceNo());
        update.setInvoiceAmount(dto.getInvoiceAmount());
        update.setInvoiceRemark(dto.getRemark());
        update.setUpdateTime(LocalDateTime.now());
        baseMapper.updateById(update);
    }

    /**
     * 获取当前登录用户，测试环境下可能没有登录态，做空值兜底
     */
    private UserDTO currentUser() {
        try {
            return userHolder.getCurrentUser();
        } catch (Exception e) {
            return null;
        }
    }

    private Long parseUserId(UserDTO user) {
        if (user == null || user.getId() == null || user.getId().isEmpty()) {
            return null;
        }
        try {
            return Long.valueOf(user.getId());
        } catch (NumberFormatException e) {
            return null;
        }
    }
}
