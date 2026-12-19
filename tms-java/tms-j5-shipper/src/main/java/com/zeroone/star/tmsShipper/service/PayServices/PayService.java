package com.zeroone.star.tmsShipper.service.PayServices;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j5.shipper.jia.OaBankQuery;
import com.zeroone.star.project.vo.j5.shipper.jia.OaBankVO;
import com.zeroone.star.tmsShipper.entity.TOaBank;
import com.zeroone.star.tmsShipper.mapper.jiamapper.TOaBankMapper;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

/**
 * <p>
 * 描述：收付款信息服务
 * </p>
 *
 * @author jia
 * @since 2026-11-24
 */
@Service
public class PayService {

    @Resource
    private TOaBankMapper oaBankMapper;

    /**
     * 分页查询银行账户列表
     *
     * @param query 分页查询条件
     * @return 银行账户分页数据
     */
    public PageDTO<OaBankVO> getBankAccountList(OaBankQuery query) {
        // 1. 构建查询条件：关键词模糊匹配开户银行、账户名称或账号
        LambdaQueryWrapper<TOaBank> wrapper = new LambdaQueryWrapper<>();
        if (StringUtils.hasText(query.getKeyword())) {
            String keyword = query.getKeyword();
            wrapper.and(w -> w.like(TOaBank::getBankName, keyword)
                    .or().like(TOaBank::getAccountName, keyword)
                    .or().like(TOaBank::getAccountNumber, keyword));
        }
        // 2. 按创建时间倒序
        wrapper.orderByDesc(TOaBank::getCreateTime);
        // 3. 分页查询
        Page<TOaBank> page = oaBankMapper.selectPage(
                new Page<>(query.getPageIndex(), query.getPageSize()), wrapper);
        // 4. 实体转 VO，封装分页结果
        return PageDTO.create(page, OaBankVO::new);
    }
}
