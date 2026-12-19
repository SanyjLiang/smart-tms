package com.zeroone.star.j1.role.service.impl;

import cn.hutool.core.collection.CollectionUtil;
import com.zeroone.star.j1.role.convert.RoleConvert;
import com.zeroone.star.j1.role.entity.Role;
import com.zeroone.star.j1.role.entity.RoleDataScope;
import com.zeroone.star.j1.role.entity.RoleEmployee;
import com.zeroone.star.j1.role.entity.RoleMenu;
import com.zeroone.star.j1.role.mapper.RoleDataScopeMapper;
import com.zeroone.star.j1.role.mapper.RoleEmployeeMapper;
import com.zeroone.star.j1.role.mapper.RoleMapper;
import com.zeroone.star.j1.role.mapper.RoleMenuMapper;
import com.zeroone.star.j1.role.service.IRoleService;
import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.cache.PermissionCacheEvictor;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.exception.j1.BusinessException;
import com.zeroone.star.project.dto.j1.role.RoleAddDTO;
import com.zeroone.star.project.dto.j1.role.RoleUpdateDTO;
import com.zeroone.star.project.vo.j1.role.RoleNameVO;
import com.zeroone.star.project.vo.j1.role.RoleVO;
import jakarta.annotation.Resource;
import lombok.RequiredArgsConstructor;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.util.List;

/**
 * <p>
 * 角色表 服务实现类
 * </p>
 *
 * @author lsj
 * @since 2026-11-18
 */
@Service
@RequiredArgsConstructor
public class RoleServiceImpl extends ServiceImpl<RoleMapper, Role> implements IRoleService {

    private final RoleConvert roleConvert;

    @Resource
    private UserHolder userHolder;

    @Resource
    private RoleEmployeeMapper roleEmployeeMapper;

    @Resource
    private RoleMenuMapper roleMenuMapper;

    @Resource
    private RoleDataScopeMapper roleDataScopeMapper;

    @Resource
    private PermissionCacheEvictor permissionCacheEvictor;

    @Override
    public List<RoleNameVO> listRoleNames() {
        List<Role> roles = this.list(new QueryWrapper<Role>()
                .eq("enterprise_id", currentEnterpriseId()));
        if(CollectionUtil.isEmpty(roles)){
            return List.of();
        }
        return roleConvert.roleListToRoleNameVOList(roles);
    }

    @Override
    public List<RoleVO> listRoles() {
        List<Role> roles = this.list(new QueryWrapper<Role>()
                .eq("enterprise_id", currentEnterpriseId()));
        if(CollectionUtil.isEmpty(roles)){
            return List.of();
        }
        return roleConvert.roleListToRoleVOList(roles);
    }

    @Override
    public Void addRole(RoleAddDTO roleAddDTO) {
        if (roleAddDTO == null){
            throw new BusinessException("角色信息不能为空");
        }
        Role role = roleConvert.roleAddDTOTORole(roleAddDTO);
        // 企业边界只允许来自当前登录态，不能信任前端传入的 enterpriseId。
        Long enterpriseId = currentEnterpriseId();
        role.setEnterpriseId(enterpriseId);
        role.setSystemFlag((byte) 0);
        String roleCode = role.getRoleCode() == null ? null : role.getRoleCode().trim();
        ensureRoleCodeUnique(enterpriseId, roleCode, null);
        role.setRoleCode(roleCode);
        boolean isSaveSuccess = this.save(role);
        if (!isSaveSuccess){
            throw new BusinessException("新增角色失败");
        }
        return null;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Void updateRole(RoleUpdateDTO roleUpdateDTO) {
        if (roleUpdateDTO == null){
            throw new BusinessException("角色信息不能为空");
        }
        Long enterpriseId = currentEnterpriseId();
        Long roleId = roleUpdateDTO.getRoleId();
        Role role = this.getById(roleId);
        if (role == null || !enterpriseId.equals(role.getEnterpriseId())) {
            throw new BusinessException("角色不存在");
        }
        if (Byte.valueOf((byte) 1).equals(role.getSystemFlag())) {
            throw new BusinessException("系统角色不可修改");
        }
        Role roleUpdate = roleConvert.roleUpdateDTOTORole(roleUpdateDTO);
        String targetRoleCode = StringUtils.hasText(roleUpdate.getRoleCode())
                ? roleUpdate.getRoleCode().trim() : role.getRoleCode();
        ensureRoleCodeUnique(enterpriseId, targetRoleCode, roleId);
        if (StringUtils.hasText(roleUpdate.getRoleCode())) {
            roleUpdate.setRoleCode(targetRoleCode);
        }
        // 系统标识属于服务端字段，不允许通过更新接口改写。
        roleUpdate.setSystemFlag(null);
        boolean isUpdateSuccess = this.updateById(roleUpdate);
        if (!isUpdateSuccess){
            throw new BusinessException("修改角色失败");
        }
        permissionCacheEvictor.evictAfterCommit(
                roleEmployeeMapper.selectAffectedEmployeeIdsByRoleId(roleId, enterpriseId));
        return null;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Void deleteRole(Long roleId) {
        if (roleId == null){
            throw new BusinessException("角色编号不能为空");
        }
        Long enterpriseId = currentEnterpriseId();
        Role role = this.getById(roleId);
        if (role == null || !enterpriseId.equals(role.getEnterpriseId())) {
            throw new BusinessException("角色不存在");
        }
        if (Byte.valueOf((byte) 1).equals(role.getSystemFlag())) {
            throw new BusinessException("系统角色不可删除");
        }
        List<Long> affectedEmployeeIds =
                roleEmployeeMapper.selectAffectedEmployeeIdsByRoleId(roleId, enterpriseId);
        boolean isDeleteSuccess = this.removeById(roleId);
        if (!isDeleteSuccess){
            throw new BusinessException("删除角色失败");
        }
        // 物理删除角色时同步清理关联，避免残留悬空的员工、菜单和数据范围关系。
        roleEmployeeMapper.delete(new QueryWrapper<RoleEmployee>()
                .eq("role_id", roleId));
        roleMenuMapper.delete(new QueryWrapper<RoleMenu>()
                .eq("role_id", roleId));
        roleDataScopeMapper.delete(new QueryWrapper<RoleDataScope>()
                .eq("role_id", roleId));
        permissionCacheEvictor.evictAfterCommit(affectedEmployeeIds);
        return null;
    }

    private void ensureRoleCodeUnique(Long enterpriseId, String roleCode, Long excludeRoleId) {
        if (!StringUtils.hasText(roleCode)) {
            throw new BusinessException("角色代码不能为空");
        }
        Long duplicateCount = baseMapper.countByEnterpriseAndRoleCode(
                enterpriseId, roleCode.trim(), excludeRoleId);
        if (duplicateCount != null && duplicateCount > 0) {
            throw new BusinessException("角色代码在当前企业内已存在");
        }
    }

    private Long currentEnterpriseId() {
        Long enterpriseId = userHolder.getCurrentEnterpriseId();
        if (enterpriseId == null) {
            throw new BusinessException("未获取到当前登录企业信息，请重新登录");
        }
        return enterpriseId;
    }
}
