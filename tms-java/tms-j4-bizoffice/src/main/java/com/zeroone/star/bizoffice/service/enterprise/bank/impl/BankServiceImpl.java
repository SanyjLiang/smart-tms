package com.zeroone.star.bizoffice.service.enterprise.bank.impl;

import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.bizoffice.entity.enterprise.bank.OaBankDO;
import com.zeroone.star.bizoffice.mapper.enterprise.bank.BankMapper;
import com.zeroone.star.bizoffice.service.enterprise.bank.IBankService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank.BankAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank.BankUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.bank.BankQuery;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankOptionVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankVO;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.BeanUtils;
import org.springframework.http.HttpStatus;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;
import org.springframework.web.server.ResponseStatusException;

import java.util.List;

/**
 * <p>
 * 描述：OA银行信息 服务实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
@Slf4j
@Service
public class BankServiceImpl extends ServiceImpl<BankMapper, OaBankDO> implements IBankService {

    @Resource
    private UserHolder userHolder;

    @Override
    public PageDTO<BankVO> listBank(BankQuery query) {
        Page<BankVO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        IPage<BankVO> result = baseMapper.selectBankList(page, query);
        return PageDTO.create((Page<BankVO>) result);
    }

    @Override
    public List<BankOptionVO> listBankOption(Long enterpriseId) {
        return baseMapper.selectBankOptionList(enterpriseId);
    }

    @Override
    public boolean addBank(BankAddDTO bankAddDTO) {
        OaBankDO bank = new OaBankDO();
        BeanUtils.copyProperties(bankAddDTO, bank);
        bank.setDeletedFlag(Boolean.FALSE);
        fillCreateUser(bank);
        return save(bank);
    }

    @Override
    public boolean updateBank(BankUpdateDTO bankUpdateDTO) {
        // 先确认记录存在且未被逻辑删除，避免更新不存在的记录返回成功
        if (getById(bankUpdateDTO.getBankId()) == null) {
            log.warn("编辑银行信息失败：bankId={} 不存在或已被逻辑删除", bankUpdateDTO.getBankId());
            return false;
        }
        return lambdaUpdate()
                .eq(OaBankDO::getBankId, bankUpdateDTO.getBankId())
                .set(OaBankDO::getBankName, bankUpdateDTO.getBankName())
                .set(OaBankDO::getAccountName, bankUpdateDTO.getAccountName())
                .set(OaBankDO::getAccountNumber, bankUpdateDTO.getAccountNumber())
                // 允许把备注清空，因此这里显式 set，而不是依赖非空字段更新策略
                .set(OaBankDO::getRemark, bankUpdateDTO.getRemark())
                .set(OaBankDO::getBusinessFlag, bankUpdateDTO.getBusinessFlag())
                .set(OaBankDO::getEnterpriseId, bankUpdateDTO.getEnterpriseId())
                .set(OaBankDO::getDisabledFlag, bankUpdateDTO.getDisabledFlag())
                .update();
    }

    /**
     * 填充创建人信息，独立运行或未登录时使用系统默认值
     *
     * @param bank 待新增的银行信息
     */
    private void fillCreateUser(OaBankDO bank) {
        long userId = 0L;
        String userName = "system";
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser != null) {
            if (StringUtils.hasText(currentUser.getId())) {
                try {
                    userId = Long.parseLong(currentUser.getId());
                } catch (NumberFormatException e) {
                    log.warn("当前用户ID不是合法数字：{}", currentUser.getId());
                }
            }
            if (StringUtils.hasText(currentUser.getUsername())) {
                userName = currentUser.getUsername();
            }
        }
        bank.setCreateUserId(userId);
        bank.setCreateUserName(userName);
    }
    @Override
    @Transactional(rollbackFor = Exception.class)
    public boolean removeBank(Long bankId) {
        if (bankId == null || bankId <= 0) {
            throw new ResponseStatusException(
                    HttpStatus.BAD_REQUEST,
                    "银行信息ID必须大于0"
            );
        }

        return baseMapper.logicDeleteBankById(bankId) > 0;
    }
}
