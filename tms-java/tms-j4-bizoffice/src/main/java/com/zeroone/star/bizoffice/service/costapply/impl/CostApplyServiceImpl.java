package com.zeroone.star.bizoffice.service.costapply.impl;

import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.zeroone.star.bizoffice.entity.costapply.OaCostApplyDO;
import com.zeroone.star.bizoffice.entity.costapply.OaCostApplyItemDO;
import com.zeroone.star.bizoffice.mapper.costapply.OaCostApplyItemMapper;
import com.zeroone.star.bizoffice.mapper.costapply.OaCostApplyMapper;
import com.zeroone.star.bizoffice.service.costapply.CostApplyService;
import com.zeroone.star.bizoffice.service.enterprise.EnterpriseAccessService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.costapply.CostApplyAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.costapply.CostApplyItemDTO;
import com.zeroone.star.project.query.j4.bizoffice.costapply.CostApplyQuery;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyItemVO;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyVO;
import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.BeanUtils;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.context.annotation.Lazy;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Propagation;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.math.BigDecimal;
import java.text.SimpleDateFormat;
import java.util.ArrayList;
import java.util.Date;
import java.util.List;
import java.util.Objects;

/**
 * <p>
 * 描述：费用管理实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Seven
 * @version 1.0.0
 */
@Service
@Slf4j
public class CostApplyServiceImpl implements CostApplyService {

    // 注入自身，批量审核时逐条走 REQUIRES_NEW 独立事务
    @Lazy
    @Autowired
    private CostApplyServiceImpl self;

    @Autowired
    private OaCostApplyMapper costApplyMapper;

    @Autowired
    private OaCostApplyItemMapper costApplyItemMapper;

    @Autowired
    private EnterpriseAccessService enterpriseAccessService;

    @Autowired
    private UserHolder userHolder;

    /**
     * 待审核状态
     */
    private static final Integer STATUS_PENDING = 1;

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void createCostApply(CostApplyAddDTO addDTO) {

        // 1. 处理主表数据：把 DTO 转换成数据库实体类 Do
        OaCostApplyDO applyDo = new OaCostApplyDO();
        BeanUtils.copyProperties(addDTO, applyDo);

        // 2. 补齐主表非空字段：主键、编号、状态、所属企业、申请金额与创建人
        applyDo.setApplyId(IdWorker.getId());
        applyDo.setApplyNo(nextApplyNo(addDTO.getApplyDate()));
        applyDo.setStatus(STATUS_PENDING);
        applyDo.setEnterpriseId(enterpriseAccessService.getCurrentEnterpriseId());
        applyDo.setTotalAmount(sumApplyAmount(addDTO.getItemList()));
        fillCreateUser(applyDo);

        // 3. 保存主表（库表主键未自增，主键由 IdWorker 预先生成）
        costApplyMapper.insertCostApply(applyDo);

        // 4. 处理明细表数据
        // 从主 DTO 里拿出前端传过来的明细列表
        List<CostApplyItemDTO> itemDTOList = addDTO.getItemList();
        
        // 如果明细列表不为空，才去处理
        if (itemDTOList != null && !itemDTOList.isEmpty()) {
            
            // 因为咱们数据库要存的是 Do 对象，所以需要把 DTO 列表转换成 Do 列表
            List<OaCostApplyItemDO> itemDoList = new ArrayList<>();
            
            for (CostApplyItemDTO itemDTO : itemDTOList) {
                OaCostApplyItemDO itemDo = new OaCostApplyItemDO();
                // 把 DTO 的属性拷贝给 Do
                BeanUtils.copyProperties(itemDTO, itemDo); 
                // 关联主表：明细主键与主表ID都由应用侧生成
                itemDo.setApplyItemId(IdWorker.getId());
                itemDo.setApplyId(applyDo.getApplyId()); 
                
                itemDoList.add(itemDo); // 放进新的列表里
            }
            
            // 5. 批量保存明细表！调用咱们之前写的 batchInsertItems
            costApplyItemMapper.batchInsertItems(itemDoList);
        }
    }

    /**
     * 生成费用编号：FYSQ + 申请日期(yyyyMMdd) + 4位当日流水号，如 FYSQ202611200011
     * @param applyDate 申请日期，为空时取当前时间
     * @return 费用编号
     */
    private String nextApplyNo(Date applyDate) {
        String prefix = "FYSQ" + new SimpleDateFormat("yyyyMMdd").format(applyDate == null ? new Date() : applyDate);
        String maxApplyNo = costApplyMapper.selectMaxApplyNo(prefix);
        int sequence = 1;
        if (StringUtils.hasText(maxApplyNo) && maxApplyNo.length() > prefix.length()) {
            try {
                sequence = Integer.parseInt(maxApplyNo.substring(prefix.length())) + 1;
            } catch (NumberFormatException e) {
                log.warn("费用编号后缀不是数字，按1重新计数：{}", maxApplyNo);
            }
        }
        return prefix + String.format("%04d", sequence);
    }

    /**
     * 明细行金额合计，明细为空时返回0
     * @param itemList 费用明细列表
     * @return 申请金额
     */
    private BigDecimal sumApplyAmount(List<CostApplyItemDTO> itemList) {
        if (itemList == null || itemList.isEmpty()) {
            return BigDecimal.ZERO;
        }
        return itemList.stream()
                .map(CostApplyItemDTO::getApplyAmount)
                .filter(Objects::nonNull)
                .reduce(BigDecimal.ZERO, BigDecimal::add);
    }

    /**
     * 填充创建人信息，取不到登录用户时记为 system
     * @param applyDo 待新增的费用申请
     */
    private void fillCreateUser(OaCostApplyDO applyDo) {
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
        applyDo.setCreateUserId(userId);
        applyDo.setCreateUserName(userName);
    }

    @Override
    public void auditCostApply(Long applyId, Integer status) {
        // 把状态更新到数据库
        costApplyMapper.updateCostApplyStatus(applyId, status);
    }

    @Override
    public List<String> batchAuditCostApply(List<Long> applyIds, Integer status) {
        List<String> failedIds = new ArrayList<>();
        for (Long applyId : applyIds) {
            try {
                // 逐条走独立事务，单条失败不影响其余申请
                self.auditOneCostApply(applyId, status);
            } catch (Exception e) {
                failedIds.add(String.valueOf(applyId));
                log.error("费用申请审核失败，ID: {}", applyId, e);
            }
        }
        return failedIds;
    }

    /**
     * 单条审核，独立事务（供批量审核内部调用）
     * @param applyId 申请单ID
     * @param status 状态（2通过，3拒绝）
     */
    @Transactional(propagation = Propagation.REQUIRES_NEW, rollbackFor = Exception.class)
    public void auditOneCostApply(Long applyId, Integer status) {
        costApplyMapper.updateCostApplyStatus(applyId, status);
    }

    @Override
    public PageDTO<CostApplyVO> queryCostApplyList(CostApplyQuery query) {
        Long enterpriseId = enterpriseAccessService.getCurrentEnterpriseId();

        // 1. 构建具体的 Page 对象 (注意这里变量类型是 Page，而不是 IPage)
        com.baomidou.mybatisplus.extension.plugins.pagination.Page<CostApplyVO> page =
                new com.baomidou.mybatisplus.extension.plugins.pagination.Page<>(query.getPageIndex(), query.getPageSize());

        // 2. 调用 Mapper 层连表分页查询 (传入 page 对象)
        costApplyMapper.selectCostApplyPage(page, query, enterpriseId);

        // 3. 将 page 转换为项目统一的 PageDTO 返回
        return PageDTO.create(page);
    }

    @Override
    public CostApplyDetailVO costApplyDetail(String applyNo) {
        // 1. 查询主表信息
        OaCostApplyDO applyDo = costApplyMapper.selectOne(
                new com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper<OaCostApplyDO>()
                        .eq(OaCostApplyDO::getApplyNo, applyNo)
        );
        if (applyDo == null) {
            return null;
        }

        CostApplyDetailVO detailVO = new CostApplyDetailVO();
        detailVO.setApplyNo(applyDo.getApplyNo());
        detailVO.setApplyDate(applyDo.getApplyDate());
        detailVO.setTotalAmount(applyDo.getTotalAmount());
        detailVO.setRemark(applyDo.getRemark());
        detailVO.setCreateTime(applyDo.getCreateTime());
        detailVO.setApplyUserName(applyDo.getCreateUserName());

        // 【改动点：直接查询部门名称填进去】
        if (applyDo.getDepartmentId() != null) {
            String deptName = costApplyMapper.selectDeptNameById(applyDo.getDepartmentId());
            detailVO.setDeptName(deptName);
        }

        // 2. 查询明细表
        List<OaCostApplyItemDO> itemDos = costApplyItemMapper.selectList(
                new com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper<OaCostApplyItemDO>()
                        .eq(OaCostApplyItemDO::getApplyId, applyDo.getApplyId())
        );

        // 3. 将明细 DO 转换为 VO
        if (itemDos != null && !itemDos.isEmpty()) {
            List<CostApplyItemVO> itemList = new java.util.ArrayList<>();
            int sort = 1;
            for (OaCostApplyItemDO itemDo : itemDos) {
                CostApplyItemVO itemVO = new CostApplyItemVO();
                itemVO.setSort(sort++);
                itemVO.setItemName(itemDo.getApplyItemName());
                itemVO.setItemAmount(itemDo.getApplyAmount());
                itemVO.setSummary(itemDo.getRemark());
                itemList.add(itemVO);
            }
            detailVO.setItemList(itemList);
        }

        // 4. 操作记录 (暂无表，留空)
        detailVO.setLogList(new java.util.ArrayList<>());

        return detailVO;
    }
}
