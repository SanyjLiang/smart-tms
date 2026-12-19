package com.zeroone.star.j1.role.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j1.role.convert.RoleDataScopeConvert;
import com.zeroone.star.j1.role.entity.Role;
import com.zeroone.star.j1.role.entity.RoleDataScope;
import com.zeroone.star.j1.role.enums.DataScopeTypeEnum;
import com.zeroone.star.j1.role.enums.DataScopeViewTypeEnum;
import com.zeroone.star.j1.role.mapper.RoleDataScopeMapper;
import com.zeroone.star.j1.role.mapper.RoleMapper;
import com.zeroone.star.j1.role.service.IRoleDataScopeService;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.exception.j1.BusinessException;
import com.zeroone.star.project.dto.j1.role.SaveRoleDataScopeDTO;
import com.zeroone.star.project.vo.j1.role.DataScopeOptionVO;
import com.zeroone.star.project.vo.j1.role.DataScopeViewOptionVO;
import com.zeroone.star.project.vo.j1.role.RoleDataScopeVO;
import jakarta.annotation.Resource;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

/**
 * <p>
 * 角色-数据范围 服务实现类
 * </p>
 *
 * @author lsj
 * @since 2026-11-18
 */
@Service
@RequiredArgsConstructor
public class RoleDataScopeServiceImpl extends ServiceImpl<RoleDataScopeMapper, RoleDataScope>
        implements IRoleDataScopeService {

    private final RoleMapper roleMapper;

    private final RoleDataScopeConvert roleDataScopeConvert;

    @Resource
    private UserHolder userHolder;

    @Override
    public List<DataScopeOptionVO> getDataScopeOptions() {
        List<DataScopeOptionVO> optionList = new ArrayList<>();
        for (DataScopeTypeEnum dataScopeType : DataScopeTypeEnum.values()) {
            DataScopeOptionVO optionVO = roleDataScopeConvert.dataScopeTypeEnumToVO(dataScopeType);
            optionVO.setViewTypeList(buildViewTypeList());
            optionList.add(optionVO);
        }
        return optionList;
    }

    @Override
    public List<RoleDataScopeVO> getRoleDataScope(Long roleId) {
        if (roleId == null) {
            throw new BusinessException("角色编号不能为空");
        }
        requireRole(roleId, currentEnterpriseId());
        LambdaQueryWrapper<RoleDataScope> wrapper = new LambdaQueryWrapper<>();
        wrapper.eq(RoleDataScope::getRoleId, roleId);
        List<RoleDataScope> roleDataScopeList = this.list(wrapper);
        return roleDataScopeConvert.roleDataScopeListToVOList(roleDataScopeList);
    }

    /**
     * 保存角色的数据范围，全量覆盖：先删该角色原有配置，再插入新配置。
     * <p>配置项传空集合表示清空该角色的数据范围。</p>
     */
    @Transactional(rollbackFor = Exception.class)
    @Override
    public String saveRoleDataScope(SaveRoleDataScopeDTO dto) {
        if (dto == null || dto.getDataScopeItemList() == null) {
            throw new BusinessException("数据范围配置不能为空");
        }

        Long roleId = dto.getRoleId();
        if (roleId == null) {
            throw new BusinessException("角色编号不能为空");
        }
        requireRole(roleId, currentEnterpriseId());

        List<SaveRoleDataScopeDTO.ScopeItem> scopeItemList = dto.getDataScopeItemList();
        List<RoleDataScope> roleDataScopeList = new ArrayList<>();
        Set<Integer> scopeTypeSet = new HashSet<>();
        for (SaveRoleDataScopeDTO.ScopeItem scopeItem : scopeItemList) {
            if (scopeItem == null) {
                throw new BusinessException("数据范围配置项不能为空");
            }
            if (!isValidDataScopeType(scopeItem.getDataScopeType())) {
                throw new BusinessException("未知的数据范围业务：" + scopeItem.getDataScopeType());
            }
            if (!isValidViewType(scopeItem.getViewType())) {
                throw new BusinessException("未知的可见范围：" + scopeItem.getViewType());
            }
            if (!scopeTypeSet.add(scopeItem.getDataScopeType())) {
                throw new BusinessException("业务项重复提交：" + scopeItem.getDataScopeType());
            }

            RoleDataScope roleDataScope = roleDataScopeConvert.scopeItemToEntity(scopeItem);
            roleDataScope.setRoleId(roleId);
            roleDataScopeList.add(roleDataScope);
        }

        LambdaQueryWrapper<RoleDataScope> wrapper = new LambdaQueryWrapper<>();
        wrapper.eq(RoleDataScope::getRoleId, roleId);
        this.remove(wrapper);

        if (!roleDataScopeList.isEmpty() && !this.saveBatch(roleDataScopeList)) {
            throw new BusinessException("保存角色数据范围失败");
        }
        return "保存成功";
    }

    private List<DataScopeViewOptionVO> buildViewTypeList() {
        List<DataScopeViewOptionVO> viewTypeList = new ArrayList<>();
        for (DataScopeViewTypeEnum viewType : DataScopeViewTypeEnum.values()) {
            viewTypeList.add(roleDataScopeConvert.viewTypeEnumToVO(viewType));
        }
        return viewTypeList;
    }

    private void requireRole(Long roleId, Long enterpriseId) {
        Role role = roleMapper.selectById(roleId);
        if (role == null || !enterpriseId.equals(role.getEnterpriseId())) {
            throw new BusinessException("角色不存在");
        }
    }

    private Long currentEnterpriseId() {
        Long enterpriseId = userHolder.getCurrentEnterpriseId();
        if (enterpriseId == null) {
            throw new BusinessException("未获取到当前登录企业信息，请重新登录");
        }
        return enterpriseId;
    }

    private boolean isValidDataScopeType(Integer dataScopeType) {
        if (dataScopeType == null) {
            return false;
        }
        for (DataScopeTypeEnum item : DataScopeTypeEnum.values()) {
            if (item.getValue().equals(dataScopeType)) {
                return true;
            }
        }
        return false;
    }

    private boolean isValidViewType(Integer viewType) {
        if (viewType == null) {
            return false;
        }
        for (DataScopeViewTypeEnum item : DataScopeViewTypeEnum.values()) {
            if (item.getValue().equals(viewType)) {
                return true;
            }
        }
        return false;
    }
}
