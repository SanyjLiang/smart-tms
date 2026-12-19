package com.zeroone.star.bizoffice.service.enterprise.invoice.impl;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.bizoffice.entity.enterprise.invoice.OaInvoiceDO;
import com.zeroone.star.bizoffice.mapper.enterprise.invoice.InvoiceMapper;
import com.zeroone.star.bizoffice.service.enterprise.EnterpriseAccessService;
import com.zeroone.star.bizoffice.service.enterprise.invoice.IInvoiceService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice.InvoiceAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice.InvoiceUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.invoice.InvoiceQuery;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.invoice.InvoiceVO;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.BeanUtils;
import org.springframework.http.HttpStatus;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;
import org.springframework.web.server.ResponseStatusException;

import java.util.Objects;

/**
 * <p>
 * 描述：发票查询、新建、修改与删除服务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
@Slf4j
@Service
@RequiredArgsConstructor
public class InvoiceServiceImpl extends ServiceImpl<InvoiceMapper, OaInvoiceDO> implements IInvoiceService {

    private static final long DEFAULT_USER_ID = 2L;

    private static final String DEFAULT_USER_NAME = "test";

    private final InvoiceMapper invoiceMapper;

    private final EnterpriseAccessService enterpriseAccessService;

    private final UserHolder userHolder;

    /**
     * 新建发票信息
     * @param dto 发票新增数据
     * @return 是否新建成功
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public boolean addInvoice(InvoiceAddDTO dto) {
        OaInvoiceDO invoice = new OaInvoiceDO();
        BeanUtils.copyProperties(dto, invoice, "createUserId", "createUserName");
        invoice.setDeletedFlag(Boolean.FALSE);

        long userId = DEFAULT_USER_ID;
        String userName = DEFAULT_USER_NAME;
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser != null) {
            if (StringUtils.hasText(currentUser.getId())) {
                try {
                    userId = Long.parseLong(currentUser.getId());
                } catch (NumberFormatException exception) {
                    log.warn("当前用户ID不是合法数字：{}", currentUser.getId());
                }
            }
            if (StringUtils.hasText(currentUser.getUsername())) {
                userName = currentUser.getUsername();
            }
        }
        invoice.setCreateUserId(userId);
        invoice.setCreateUserName(userName);

        return invoiceMapper.insert(invoice) > 0;
    }

    /**
     * 获取发票列表（条件+分页）
     * @param query 查询条件
     * @return 分页发票数据
     */
    @Override
    @Transactional(readOnly = true)
    public PageDTO<InvoiceVO> listInvoicePage(InvoiceQuery query) {
        Page<OaInvoiceDO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        Page<OaInvoiceDO> result = invoiceMapper.selectInvoicePage(page, query);
        return PageDTO.create(result, invoice -> {
            InvoiceVO vo = new InvoiceVO();
            BeanUtils.copyProperties(invoice, vo);
            return vo;
        });
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void updateInvoice(InvoiceUpdateDTO dto) {
        checkInvoiceId(dto == null ? null : dto.getInvoiceId());
        Long enterpriseId = enterpriseAccessService.checkEnterprise(dto.getEnterpriseId());
        OaInvoiceDO invoice = getInvoiceForUpdate(dto.getInvoiceId(), enterpriseId);
        // 相同内容重复提交仍返回成功，避免受数据库“实际更新行数”配置影响
        if (hasSameBusinessFields(invoice, dto)) {
            return;
        }
        invoice.setInvoiceHeads(dto.getInvoiceHeads());
        invoice.setTaxpayerIdentificationNumber(dto.getTaxpayerIdentificationNumber());
        invoice.setAccountNumber(dto.getAccountNumber());
        invoice.setBankName(dto.getBankName());
        invoice.setRemark(dto.getRemark());
        invoice.setDisabledFlag(dto.getDisabledFlag());
        if (invoiceMapper.updateInvoice(invoice, enterpriseId) != 1) {
            throw new ResponseStatusException(HttpStatus.CONFLICT, "发票修改失败，请刷新后重试");
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void removeInvoice(Long invoiceId) {
        checkInvoiceId(invoiceId);
        Long enterpriseId = enterpriseAccessService.getCurrentEnterpriseId();
        getInvoiceForUpdate(invoiceId, enterpriseId);
        if (invoiceMapper.deleteInvoice(invoiceId, enterpriseId) != 1) {
            throw new ResponseStatusException(HttpStatus.CONFLICT, "发票删除失败，请刷新后重试");
        }
    }

    private void checkInvoiceId(Long invoiceId) {
        if (invoiceId == null || invoiceId <= 0) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "发票ID必须大于0");
        }
    }

    private OaInvoiceDO getInvoiceForUpdate(Long invoiceId, Long enterpriseId) {
        OaInvoiceDO invoice = invoiceMapper.selectInvoiceForUpdate(invoiceId, enterpriseId);
        if (invoice == null) {
            throw new ResponseStatusException(HttpStatus.NOT_FOUND, "发票不存在或已删除");
        }
        return invoice;
    }

    private boolean hasSameBusinessFields(OaInvoiceDO invoice, InvoiceUpdateDTO dto) {
        return Objects.equals(invoice.getInvoiceHeads(), dto.getInvoiceHeads())
                && Objects.equals(invoice.getTaxpayerIdentificationNumber(), dto.getTaxpayerIdentificationNumber())
                && Objects.equals(invoice.getAccountNumber(), dto.getAccountNumber())
                && Objects.equals(invoice.getBankName(), dto.getBankName())
                && Objects.equals(invoice.getRemark(), dto.getRemark())
                && Objects.equals(invoice.getDisabledFlag(), dto.getDisabledFlag());
    }
}
