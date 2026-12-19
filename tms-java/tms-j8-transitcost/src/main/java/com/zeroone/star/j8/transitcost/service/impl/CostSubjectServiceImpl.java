package com.zeroone.star.j8.transitcost.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.baomidou.mybatisplus.core.conditions.update.UpdateWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j8.transitcost.entity.CostSubjectDO;
import com.zeroone.star.j8.transitcost.mapper.CostSubjectMapper;
import com.zeroone.star.j8.transitcost.converter.MsCostSubjectMapper;
import com.zeroone.star.j8.transitcost.service.CostSubjectService;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostSubjectAddDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostSubjectDTO;
import com.zeroone.star.project.query.j8.transitcost.CostSubjectQuery;
import com.zeroone.star.project.vo.j8.transitcost.CostSubjectNameVO;
import com.zeroone.star.project.vo.j8.transitcost.CostSubjectVO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.util.List;

/**
 * <p>
 * 费用科目 服务实现类
 * </p>
 *
 * @author smartass
 * @since 2026-11-23
 */
@Service
public class CostSubjectServiceImpl extends ServiceImpl<CostSubjectMapper, CostSubjectDO> implements CostSubjectService {

    @Resource
    private CostSubjectMapper costSubjectMapper;

    @Resource
    private MsCostSubjectMapper msCostSubjectMapper;

    @Override
    public List<CostSubjectNameVO> listCostSubjectName() {
        return costSubjectMapper.selectCategoryName();
    }

    @Override
    public PageDTO<CostSubjectVO> listCostSubject(CostSubjectQuery costSubjectQuery) {
        QueryWrapper<CostSubjectDO> wrapper = new QueryWrapper<>();
        wrapper.like(StringUtils.hasText(costSubjectQuery.getCategoryName()), "category_name", costSubjectQuery.getCategoryName());
        wrapper.eq(costSubjectQuery.getCostType() != null && costSubjectQuery.getCostType() != -1, "cost_type", costSubjectQuery.getCostType());
        wrapper.eq(costSubjectQuery.getPayMode() != null && costSubjectQuery.getPayMode() != -1, "pay_mode", costSubjectQuery.getPayMode());
        wrapper.orderBy(true, true, "cost_type", "sort");
        Page<CostSubjectDO> result = costSubjectMapper.selectPage(new Page<>(costSubjectQuery.getPageIndex(), costSubjectQuery.getPageSize()), wrapper);
        return PageDTO.create(result, src -> msCostSubjectMapper.costSubjectDOToCostSubjectVO(src));
    }

    @Override
    public Long saveCostSubject(CostSubjectAddDTO costSubjectAddDTO) {
        CostSubjectDO costSubjectDO = msCostSubjectMapper.costSubjectAddDTOToCostSubjectDO(costSubjectAddDTO);
        // 插入成功后 MyBatis-Plus 会把雪花 ID 回填到 DO，返回该 ID 给前端
        return costSubjectMapper.insert(costSubjectDO) > 0 ? costSubjectDO.getCategoryId() : null;
    }

    @Override
    public Boolean updateCostSubject(CostSubjectDTO costSubjectDTO) {
        UpdateWrapper<CostSubjectDO> wrapper = new UpdateWrapper<>();
        wrapper.set(StringUtils.hasText(costSubjectDTO.getCategoryName()), "category_name", costSubjectDTO.getCategoryName());
        wrapper.set("cost_type", costSubjectDTO.getCostType());
        wrapper.set("pay_mode", costSubjectDTO.getPayMode());
        wrapper.set("sort", costSubjectDTO.getSort());
        wrapper.eq("category_id", costSubjectDTO.getCategoryId());
        return costSubjectMapper.update(null, wrapper) > 0;
    }

    @Override
    public Boolean removeCostSubject(Long costSubjectId) {
        UpdateWrapper<CostSubjectDO> wrapper = new UpdateWrapper<>();
        wrapper.eq("category_id", costSubjectId);
        return costSubjectMapper.delete(wrapper) > 0;
    }
}
