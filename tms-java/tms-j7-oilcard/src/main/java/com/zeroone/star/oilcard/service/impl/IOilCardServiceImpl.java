package com.zeroone.star.oilcard.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.OilCardAddDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.OilCardModifyDTO;
import com.zeroone.star.oilcard.entity.OilCard;
import com.zeroone.star.oilcard.mapper.MsOilCardMapper;
import com.zeroone.star.oilcard.mapper.OilCardMapper;
import com.zeroone.star.project.query.j7.oil.oilm.OilCardQuery;
import com.zeroone.star.oilcard.service.IOilCardService;
import com.zeroone.star.project.vo.j7.oil.oilm.MasterCardNoVO;
import com.zeroone.star.project.vo.j7.oil.oilm.OilCardVO;
import org.springframework.stereotype.Service;

import jakarta.annotation.Resource;

import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.math.BigDecimal;
import java.util.List;

@Service
public class IOilCardServiceImpl implements IOilCardService{
    @Resource
    private MsOilCardMapper msMapper;
    @Resource
    private OilCardMapper oilCardMapper;
    @Resource
    private UserHolder userHolder;
    @Override
    public PageDTO<OilCardVO> getOilCardList(OilCardQuery query) {
        //默认第一页，每页十条
        long pageIndex = query.getPageIndex() <=0 ? 1 : query.getPageIndex();
        long pageSize = query.getPageSize() <=0 ? 10 : query.getPageSize();
        //构建分页对象
        Page<OilCardVO> page = new Page<>(pageIndex, pageSize);
        //执行分页查询
        List<OilCardVO> resultPage = oilCardMapper.selectOilCardPage(page, query);
        page.setRecords(resultPage);
        return PageDTO.create(page);
    }

    @Override
    public List<MasterCardNoVO> queryMasterCardNoList(Long enterpriseId) {
        // 只查主卡
        // 禁用的主卡也要返回
        List<OilCard> masterList = oilCardMapper.selectList(Wrappers.<OilCard>lambdaQuery()
                .eq(OilCard::getType, 1)
                .eq(enterpriseId != null, OilCard::getEnterpriseId, enterpriseId)
                .orderByAsc(OilCard::getOilCardNo));

        return masterList.stream().map(card -> {
            MasterCardNoVO vo = new MasterCardNoVO();
            vo.setOilCardId(card.getOilCardId());
            vo.setOilCardNo(card.getOilCardNo());
            return vo;
        }).toList();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addOilCard(OilCardAddDTO dto) {
        //卡号要唯一
        Long count = oilCardMapper.selectCount(new QueryWrapper<OilCard>().eq("oil_card_no", dto.getOilCardNo()));
        if(count!=null && count>0){
            throw new RuntimeException("油卡卡号已存在");
        }
        //副卡必须挂在一个有效主卡下面
        if (Integer.valueOf(2).equals(dto.getType())) {
            if (dto.getMasterOilCardId() == null || dto.getMasterOilCardId() <= 0) {
                throw new IllegalArgumentException("副卡必须挂在一个有效主卡下面");
            }
            OilCard master = oilCardMapper.selectById(dto.getMasterOilCardId());
            if (master == null || !Integer.valueOf(1).equals(master.getType())) {
                throw new IllegalArgumentException("主卡不存在");
            }
            if (dto.getEnterpriseId() != null && !dto.getEnterpriseId().equals(master.getEnterpriseId())) {
                throw new IllegalArgumentException("主卡和油卡不属于同一个企业");
            }
        }
        //组装油卡信息
        OilCard entity =msMapper.oilCardAddDtoToOilCard(dto);
        entity.setMasterOilCardId(Integer.valueOf(1).equals(dto.getType())?0L:dto.getMasterOilCardId());
        BigDecimal begin = dto.getBeginBalance()==null?BigDecimal.ZERO:dto.getBeginBalance();
        entity.setBeginBalance(begin);
        entity.setBalance(begin);
        entity.setPreDistributionBalance(BigDecimal.ZERO);
        entity.setPreRechargeAmount(dto.getPreRechargeAmount()==null?BigDecimal.ZERO:dto.getPreRechargeAmount());
        entity.setFixedPointFlag(Boolean.TRUE.equals(dto.getFixedPointFlag()));
        entity.setDisabledFlag(Boolean.TRUE.equals(dto.getDisabledFlag()));
        entity.setDeletedFlag(Boolean.FALSE);
        //创建人信息
        UserDTO user=userHolder.getCurrentUser();
        if(user==null||!StringUtils.hasText(user.getId())){
            throw new RuntimeException("用户信息不存在");
        }
        entity.setCreateUserId(Long.valueOf(user.getId()));
        entity.setCreateUserName(user.getUsername());
        //添加到数据库
        oilCardMapper.insert(entity);
        return entity.getOilCardId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void updateOilCard(OilCardModifyDTO dto) {
        //记录必须存在
        OilCard old = oilCardMapper.selectById(dto.getOilCardId());
        if (old == null) {
            throw new IllegalArgumentException("油卡不存在或已删除");
        }

        //卡号唯一，但排除自己
        Long count = oilCardMapper.selectCount(Wrappers.<OilCard>lambdaQuery()
                .eq(OilCard::getOilCardNo, dto.getOilCardNo())
                .ne(OilCard::getOilCardId, dto.getOilCardId()));
        if (count != null && count > 0) {
            throw new IllegalArgumentException("油卡卡号已存在");
        }

        //副卡：主卡必须存在；主卡禁用时不能把副卡改成启用
        if (Integer.valueOf(2).equals(old.getType())) {
            OilCard master = oilCardMapper.selectById(old.getMasterOilCardId());
            if (master == null) {
                throw new IllegalArgumentException("关联主卡不存在，请先处理主卡");
            }
            if (Boolean.TRUE.equals(master.getDisabledFlag())
                    && Boolean.FALSE.equals(dto.getDisabledFlag())) {
                throw new IllegalArgumentException("主卡已禁用，不能启用副卡");
            }
        }

        //只更新允许修改的字段
        OilCard update = msMapper.oilCardDtoToOilCard(dto);
        oilCardMapper.updateById(update);

        // 5. 主卡由启用改为禁用时，级联禁用其下所有副卡
        if (Integer.valueOf(1).equals(old.getType())
                && !Boolean.TRUE.equals(old.getDisabledFlag())
                && Boolean.TRUE.equals(dto.getDisabledFlag())) {
            oilCardMapper.update(Wrappers.<OilCard>lambdaUpdate()
                    .eq(OilCard::getMasterOilCardId, old.getOilCardId())
                    .set(OilCard::getDisabledFlag, Boolean.TRUE));
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public List<Long> deleteOilCard(List<Long> ids) {
        if (ids == null || ids.isEmpty()) {
            return List.of();
        }
        // 先过滤ID
        List<Long> existIds = oilCardMapper.selectByIds(ids).stream()
                .map(OilCard::getOilCardId)
                .toList();
        if (existIds.isEmpty()) {
            return List.of();
        }
        oilCardMapper.deleteByIds(existIds);
        return existIds;
    }
}
