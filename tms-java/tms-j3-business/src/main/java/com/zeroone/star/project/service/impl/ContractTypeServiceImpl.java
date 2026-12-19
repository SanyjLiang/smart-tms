package com.zeroone.star.project.service.impl;

import cn.hutool.core.bean.BeanUtil;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeAddDTO;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeDTO;
import com.zeroone.star.project.entity.ContractTypeDO;
import com.zeroone.star.project.mapper.ContractTypeMapper;
import com.zeroone.star.project.query.j3.contracttype.ContractTypeQuery;
import com.zeroone.star.project.service.IContractTypeService;
import com.zeroone.star.project.vo.j3.contracttype.ContractTypeNameVO;
import com.zeroone.star.project.vo.j3.contracttype.ContractTypeVO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Objects;

/**
 * 业务资料-合同类型服务实现类
 *
 * @author j3
 * @since 2026-11-24
 */
@Service
public class ContractTypeServiceImpl extends ServiceImpl<ContractTypeMapper, ContractTypeDO> implements IContractTypeService {

    @Resource
    private UserHolder userHolder;

    /**
     * 查询合同类型名称列表
     */
    @Override
    public List<ContractTypeNameVO> listContractTypeNames() {
        return baseMapper.selectContractTypeNames().stream()
                .map(contractType -> BeanUtil.copyProperties(contractType, ContractTypeNameVO.class))
                .toList();
    }

    /**
     * 分页条件查询合同类型列表
     */
    @Override
    public IPage<ContractTypeVO> listContractTypes(ContractTypeQuery query) {

        Page<ContractTypeDO> page = new Page<>(
                query.getPageIndex(),
                query.getPageSize()
        );

        return baseMapper.selectContractTypePage(page, query)
                .convert(contractType -> BeanUtil.copyProperties(contractType, ContractTypeVO.class));
    }

    /**
     * 新增合同类型
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long saveContractType(ContractTypeAddDTO dto) {

        // 1. 获取当前登录用户
        UserDTO currentUser = userHolder.getCurrentUser();

        if (currentUser == null
                || currentUser.getId() == null
                || currentUser.getUsername() == null
                || currentUser.getUsername().isBlank()) {
            throw new IllegalStateException("无法获取当前登录用户信息");
        }

        // 2. 将用户ID转换为Long
        Long userId;

        try {
            userId = Long.valueOf(currentUser.getId());
        } catch (NumberFormatException e) {
            throw new IllegalStateException("当前登录用户ID格式错误", e);
        }

        // 3. 校验排序与合同模板类型
        if (dto.getSeq() != null && dto.getSeq() < 0) {
            throw new IllegalArgumentException("排序不能小于0");
        }

        Integer templateType = dto.getTemplateType();

        if (templateType != null
                && templateType != 1
                && templateType != 5
                && templateType != 10) {
            throw new IllegalArgumentException("合同模板类型不合法");
        }

        String name = dto.getName().trim();
        if (baseMapper.countByName(name, null) > 0) {
            throw new IllegalArgumentException("合同类型名称已存在：" + name);
        }

        // 4. 将DTO转换为DO
        LocalDateTime now = LocalDateTime.now();
        ContractTypeDO contractType = new ContractTypeDO()
                .setName(name)
                .setSeq(dto.getSeq())
                .setRemark(dto.getRemark())
                .setTemplateId(dto.getTemplateId())
                .setTemplateType(dto.getTemplateType())
                .setDeletedFlag(0)
                .setCreateUserId(userId)
                .setCreateUserName(currentUser.getUsername().trim())
                .setCreateTime(now)
                .setUpdateTime(now);

        // 5. 插入数据库
        int rows = baseMapper.insert(contractType);

        // 6. 判断新增是否成功
        if (rows != 1) {
            throw new IllegalStateException("新增合同类型失败");
        }

        // 7. 返回新增记录ID
        return contractType.getContractTypeId();
    }

    /**
     * 修改合同类型
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long updateContractType(ContractTypeDTO dto) {

        // 1. 获取需要修改的合同类型ID
        Long contractTypeId = dto.getContractTypeId();

        // 2. 查询原有记录
        ContractTypeDO oldData =
                baseMapper.selectById(contractTypeId);

        // 3. 判断记录是否存在
        if (oldData == null || !Integer.valueOf(0).equals(oldData.getDeletedFlag())) {
            throw new IllegalArgumentException(
                    "合同类型不存在或已被删除");
        }

        // 4. 校验排序与合同模板类型
        if (dto.getSeq() != null && dto.getSeq() < 0) {
            throw new IllegalArgumentException("排序不能小于0");
        }

        Integer templateType = dto.getTemplateType();

        if (templateType != null
                && templateType != 1
                && templateType != 5
                && templateType != 10) {
            throw new IllegalArgumentException(
                    "合同模板类型不合法");
        }

        String name = dto.getName().trim();

        // 5. 如果内容没有变化，直接返回ID
        if (Objects.equals(oldData.getName(), name)
                && Objects.equals(oldData.getSeq(), dto.getSeq())
                && Objects.equals(oldData.getRemark(), dto.getRemark())
                && Objects.equals(oldData.getTemplateId(), dto.getTemplateId())
                && Objects.equals(oldData.getTemplateType(), templateType)) {
            return contractTypeId;
        }

        if (baseMapper.countByName(name, contractTypeId) > 0) {
            throw new IllegalArgumentException("合同类型名称已存在：" + name);
        }

        // 6. 构造更新条件
        LambdaUpdateWrapper<ContractTypeDO> wrapper =
                new LambdaUpdateWrapper<>();

        wrapper
                .eq(ContractTypeDO::getContractTypeId, contractTypeId)
                .eq(ContractTypeDO::getDeletedFlag, 0)
                .set(ContractTypeDO::getName, name)
                .set(ContractTypeDO::getSeq, dto.getSeq())
                .set(ContractTypeDO::getRemark, dto.getRemark())
                .set(ContractTypeDO::getTemplateId, dto.getTemplateId())
                .set(ContractTypeDO::getTemplateType, templateType)
                .set(ContractTypeDO::getUpdateTime, LocalDateTime.now());

        // 7. 执行数据库更新
        int rows = baseMapper.update(null, wrapper);

        // 8. 判断修改是否成功
        if (rows != 1) {
            throw new IllegalStateException("修改合同类型失败");
        }

        // 9. 返回合同类型ID
        return contractTypeId;
    }

    /**
     * 批量删除合同类型
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public List<Long> removeContractType(List<Long> ids) {

        // 1. 校验ID列表不能为空
        if (ids == null || ids.isEmpty()) {
            throw new IllegalArgumentException("请选择要删除的合同类型");
        }

        // 2. 校验每个ID是否合法
        for (Long id : ids) {
            if (id == null || id <= 0) {
                throw new IllegalArgumentException("合同类型ID不合法");
            }
        }

        // 3. 对ID列表进行去重
        List<Long> uniqueIds =
                new ArrayList<>(new LinkedHashSet<>(ids));

        // 4. 构造批量删除条件
        LambdaQueryWrapper<ContractTypeDO> wrapper =
                new LambdaQueryWrapper<>();

        wrapper.in(
                ContractTypeDO::getContractTypeId,
                uniqueIds
        );

        // 5. 执行批量逻辑删除
        int rows = baseMapper.delete(wrapper);

        // 6. 检查实际删除数量
        if (rows != uniqueIds.size()) {
            throw new IllegalStateException(
                    "部分合同类型不存在或已被删除，批量删除失败");
        }

        // 7. 返回删除成功的ID列表
        return uniqueIds;
    }
}
