package com.zeroone.star.j8.transitcost.service.impl;

import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j8.transitcost.entity.TCarCostBasicInfo;
import com.zeroone.star.j8.transitcost.entity.TWaybill;
import com.zeroone.star.j8.transitcost.mapper.CostDailyMapper;
import com.zeroone.star.j8.transitcost.mapper.TWaybillMapper;
import com.zeroone.star.j8.transitcost.service.CostDailyService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostDailyConfirmDTO;
import com.zeroone.star.project.dto.j8.transitcost.UpdateFreightDTO;
import com.zeroone.star.project.query.j8.transitcost.CostDailyQuery;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyDetailExportVO;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyVO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.CollectionUtils;

import java.util.Collections;
import java.util.List;
import java.util.Objects;

/**
 * <p>
 * 描述：费用日报 服务实现类
 * </p>
 * 版权：&copy;01星球
 * 地址：01星球总部
 *
 * @author ying
 * @version 1.0.0
 */
@Service
public class CostDailyServiceImpl implements CostDailyService {

    @Resource
    private CostDailyMapper costDailyMapper;

    @Resource
    private TWaybillMapper waybillMapper;

    @Resource
    private UserHolder userHolder;

    /**
     * 运单已提交核算的标记值
     */
    private static final int SUBMIT_RECEIVE_FLAG_DONE = 1;

    @Override
    public PageDTO<CostDailyVO> queryPage(CostDailyQuery query) {
        Page<CostDailyVO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        costDailyMapper.queryPage(page, query);
        return PageDTO.create(page);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public boolean confirm(CostDailyConfirmDTO dto) {
        if (CollectionUtils.isEmpty(dto.getIds()) || dto.getConfirmFlag() == null) {
            return false;
        }
        // costDailyId 取自 t_car_cost_basic_info.basic_info_id，确认即更新该表状态
        LambdaUpdateWrapper<TCarCostBasicInfo> updateWrapper = new LambdaUpdateWrapper<>();
        updateWrapper.in(TCarCostBasicInfo::getBasicInfoId, dto.getIds())
                .set(TCarCostBasicInfo::getConfirmFlag, dto.getConfirmFlag().byteValue());
        return costDailyMapper.update(null, updateWrapper) > 0;
    }

    @Override
    public List<CostDailyDetailExportVO> queryForExport(CostDailyQuery query) {
        List<CostDailyDetailExportVO> list = costDailyMapper.queryList(query);
        return CollectionUtils.isEmpty(list) ? Collections.emptyList() : list;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void updateFreight(UpdateFreightDTO dto) {
        if (dto == null || dto.getWaybillId() == null) {
            throw new IllegalArgumentException("运单不能为空");
        }
        if (dto.getReceiveAmount() == null) {
            throw new IllegalArgumentException("运费不能为空");
        }
        if (dto.getReceiveAmount().signum() < 0) {
            throw new IllegalArgumentException("运费不能为负数");
        }
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null) {
            throw new IllegalStateException("未获取到登录用户信息，请重新登录");
        }
        Long enterpriseId = user.getEnterpriseId();
        // 企业隔离 + 存在性校验
        TWaybill waybill = waybillMapper.selectById(dto.getWaybillId());
        if (waybill == null || !Objects.equals(waybill.getEnterpriseId(), enterpriseId)) {
            throw new IllegalArgumentException("运单不存在");
        }
        // 业务规则：已提交核算的运单不允许再改运费（否则会与收款单金额不一致）
        if (Objects.equals(waybill.getSubmitReceiveFlag(), (byte) SUBMIT_RECEIVE_FLAG_DONE)) {
            throw new IllegalArgumentException("该运单已提交核算，不能修改运费");
        }
        if (costDailyMapper.updateFreight(dto.getWaybillId(), enterpriseId, dto.getReceiveAmount()) <= 0) {
            throw new IllegalArgumentException("运费修改失败，请刷新后重试");
        }
    }
}
