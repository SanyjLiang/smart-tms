package com.zeroone.star.j7.maintain.service.impl;

import cn.hutool.core.convert.Convert;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j7.maintain.entity.Repair;
import com.zeroone.star.j7.maintain.entity.RepairContent;
import com.zeroone.star.j7.maintain.mapper.RepairContentMapper;
import com.zeroone.star.j7.maintain.mapper.RepairMapper;
import com.zeroone.star.j7.maintain.service.IRepairService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.RepairAddDTO;
import com.zeroone.star.project.dto.j7.maintain.RepairContentDTO;
import com.zeroone.star.project.dto.j7.maintain.RepairDTO;
import com.zeroone.star.project.query.j7.maintain.RepairQuery;
import com.zeroone.star.project.vo.j7.maintain.RepairContentVO;
import com.zeroone.star.project.vo.j7.maintain.RepairVO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.util.Collections;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：维修 服务实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
@Service
public class RepairServiceImpl extends ServiceImpl<RepairMapper, Repair> implements IRepairService {

    /**
     * 未删除标记
     */
    private static final int NOT_DELETED = 0;

    /**
     * 已删除标记
     */
    private static final int DELETED = 1;

    @Resource
    private RepairContentMapper repairContentMapper;

    @Resource
    private UserHolder userHolder;

    @Override
    public PageDTO<RepairVO> listRepair(RepairQuery query) {
        if (query.getCreateTimeStart() != null && query.getCreateTimeEnd() != null
                && query.getCreateTimeStart().isAfter(query.getCreateTimeEnd())) {
            throw new IllegalArgumentException("创建时间起始不能晚于结束时间");
        }

        Page<RepairVO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        baseMapper.selectRepairPage(page, query);

        List<RepairVO> rows = page.getRecords();
        if (rows != null && !rows.isEmpty()) {
            List<Long> repairIds = rows.stream()
                    .map(RepairVO::getRepairId)
                    .collect(Collectors.toList());
            Map<Long, List<RepairContentVO>> contentMap = repairContentMapper
                    .selectListByRepairIds(repairIds)
                    .stream()
                    .collect(Collectors.groupingBy(RepairContentVO::getRepairId));
            rows.forEach(vo -> vo.setContents(
                    contentMap.getOrDefault(vo.getRepairId(), Collections.emptyList())));
        }
        return PageDTO.create(page);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addRepair(RepairAddDTO addDTO) {
        UserDTO currentUser = getCurrentUser();
        Long enterpriseId = resolveEnterpriseId(addDTO.getModuleType(), addDTO.getModuleId());
        validateRepairPlant(addDTO.getRepairPlantId());

        Repair repair = new Repair();
        repair.setModuleType(addDTO.getModuleType());
        repair.setModuleId(addDTO.getModuleId());
        repair.setEnterpriseId(enterpriseId);
        repair.setRepairPlantId(addDTO.getRepairPlantId());
        repair.setRepairPerson(addDTO.getRepairPerson().trim());
        repair.setRepairDate(addDTO.getRepairDate().atStartOfDay());
        repair.setAttachment(addDTO.getAttachment());
        repair.setRemark(addDTO.getRemark());
        repair.setDeletedFlag(NOT_DELETED);
        repair.setCreateUserId(Convert.toLong(currentUser.getId()));
        repair.setCreateUserName(currentUser.getUsername());
        LocalDateTime now = LocalDateTime.now();
        repair.setCreateTime(now);
        repair.setUpdateTime(now);

        if (!save(repair)) {
            throw new IllegalStateException("新增维修失败");
        }
        saveContents(repair.getRepairId(), addDTO.getContents());
        return repair.getRepairId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long modifyRepair(RepairDTO repairDTO) {
        UserDTO currentUser = getCurrentUser();
        Repair exists = getById(repairDTO.getRepairId());
        if (exists == null || !Integer.valueOf(NOT_DELETED).equals(exists.getDeletedFlag())) {
            throw new IllegalArgumentException("维修记录不存在或已删除");
        }
        Long enterpriseId = resolveEnterpriseId(repairDTO.getModuleType(), repairDTO.getModuleId());
        validateRepairPlant(repairDTO.getRepairPlantId());

        // 使用 UpdateWrapper 显式 set，确保 attachment/remark 置空时也能写入数据库
        LambdaUpdateWrapper<Repair> wrapper = new LambdaUpdateWrapper<>();
        wrapper.eq(Repair::getRepairId, repairDTO.getRepairId())
                .eq(Repair::getDeletedFlag, NOT_DELETED)
                .set(Repair::getModuleType, repairDTO.getModuleType())
                .set(Repair::getModuleId, repairDTO.getModuleId())
                .set(Repair::getEnterpriseId, enterpriseId)
                .set(Repair::getRepairPlantId, repairDTO.getRepairPlantId())
                .set(Repair::getRepairPerson, repairDTO.getRepairPerson().trim())
                .set(Repair::getRepairDate, repairDTO.getRepairDate().atStartOfDay())
                .set(Repair::getAttachment, repairDTO.getAttachment())
                .set(Repair::getRemark, repairDTO.getRemark())
                .set(Repair::getUpdateUserId, Convert.toLong(currentUser.getId()))
                .set(Repair::getUpdateUserName, currentUser.getUsername())
                .set(Repair::getUpdateTime, LocalDateTime.now());
        if (!update(wrapper)) {
            throw new IllegalArgumentException("维修记录不存在或已删除");
        }

        // 维修内容全量替换：先删除旧内容，再写入新内容
        repairContentMapper.delete(new LambdaQueryWrapper<RepairContent>()
                .eq(RepairContent::getRepairId, repairDTO.getRepairId()));
        saveContents(repairDTO.getRepairId(), repairDTO.getContents());
        return repairDTO.getRepairId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long removeRepair(Long repairId) {
        UserDTO currentUser = getCurrentUser();
        // 逻辑删除：只置删除标记，维修内容保留，便于追溯
        LambdaUpdateWrapper<Repair> wrapper = new LambdaUpdateWrapper<>();
        wrapper.set(Repair::getDeletedFlag, DELETED)
                .set(Repair::getUpdateUserId, Convert.toLong(currentUser.getId()))
                .set(Repair::getUpdateUserName, currentUser.getUsername())
                .set(Repair::getUpdateTime, LocalDateTime.now())
                .eq(Repair::getRepairId, repairId)
                .eq(Repair::getDeletedFlag, NOT_DELETED);
        if (!update(wrapper)) {
            throw new IllegalArgumentException("维修记录不存在或已删除");
        }
        return repairId;
    }

    /**
     * 按维修类型校验维修对象是否存在，并带出其所属企业ID
     * @param moduleType 维修类型 1车辆 2挂车
     * @param moduleId   维修对象ID
     * @return 维修对象所属企业ID
     */
    private Long resolveEnterpriseId(Integer moduleType, Long moduleId) {
        if (moduleType == null || (moduleType != 1 && moduleType != 2)) {
            throw new IllegalArgumentException("维修类型不合法");
        }
        Long enterpriseId = Integer.valueOf(1).equals(moduleType)
                ? baseMapper.selectVehicleEnterpriseId(moduleId)
                : baseMapper.selectBracketEnterpriseId(moduleId);
        if (enterpriseId == null) {
            throw new IllegalArgumentException(Integer.valueOf(1).equals(moduleType)
                    ? "维修车辆不存在或已删除" : "维修挂车不存在或已删除");
        }
        return enterpriseId;
    }

    /**
     * 校验维修厂家存在且未删除
     * @param repairPlantId 维修厂家ID
     */
    private void validateRepairPlant(Long repairPlantId) {
        if (baseMapper.countActiveRepairPlant(repairPlantId) <= 0) {
            throw new IllegalArgumentException("维修厂家不存在或已删除");
        }
    }

    /**
     * 保存维修内容
     * @param repairId 维修ID
     * @param contents 维修内容列表
     */
    private void saveContents(Long repairId, List<RepairContentDTO> contents) {
        LocalDateTime now = LocalDateTime.now();
        for (RepairContentDTO dto : contents) {
            RepairContent entity = new RepairContent();
            entity.setRepairId(repairId);
            entity.setRepairContent(dto.getRepairContent().trim());
            entity.setRepairAmount(dto.getRepairAmount());
            entity.setCreateTime(now);
            entity.setUpdateTime(now);
            if (repairContentMapper.insert(entity) != 1) {
                throw new IllegalStateException("保存维修内容失败");
            }
        }
    }

    /**
     * 获取当前登录用户，取不到直接中止操作，避免写入空白的创建人信息
     * @return 当前登录用户
     */
    private UserDTO getCurrentUser() {
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser == null || currentUser.getId() == null
                || !StringUtils.hasText(currentUser.getUsername())) {
            throw new IllegalStateException("未获取到当前登录用户");
        }
        return currentUser;
    }
}
