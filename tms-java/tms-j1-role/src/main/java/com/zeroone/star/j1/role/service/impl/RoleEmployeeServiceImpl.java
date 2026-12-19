package com.zeroone.star.j1.role.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j1.role.entity.RoleEmployee;
import com.zeroone.star.j1.role.entity.Role;
import com.zeroone.star.j1.role.mapper.RoleEmployeeMapper;
import com.zeroone.star.j1.role.mapper.RoleMapper;
import com.zeroone.star.j1.role.service.IRoleEmployeeService;
import com.zeroone.star.project.components.cache.PermissionCacheEvictor;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.exception.j1.BusinessException;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.role.RoleEmployeeBatchDTO;
import com.zeroone.star.project.query.j1.role.RoleEmployeeQuery;
import com.zeroone.star.project.vo.j1.role.RoleEmployeeVO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.Collections;
import java.util.HashSet;
import java.util.List;
import java.util.Objects;
import java.util.Set;
import java.util.stream.Collectors;

/**
 * 角色-员工关联表服务实现类。
 *
 * 一. 提供角色-员工关联的查询、批量添加、批量移除
 * 二. 采用 ServiceImpl 风格，复用 MyBatis-Plus 内置能力
 *
 * @author lsj
 * @since 2026-11-18
 */
@Service
public class RoleEmployeeServiceImpl extends ServiceImpl<RoleEmployeeMapper, RoleEmployee>
        implements IRoleEmployeeService {

    @Resource
    private RoleMapper roleMapper;

    @Resource
    private UserHolder userHolder;

    @Resource
    private PermissionCacheEvictor permissionCacheEvictor;

    /**
     * 分页查询指定角色下的员工列表。
     * <p>
     * 一. 必传 roleId，可选按 actualName / loginName / phone 模糊筛选
     * 二. 关联 t_employee 表，自动过滤已删除和已离职员工
     * </p>
     */
    @Override
    public PageDTO<RoleEmployeeVO> queryRoleEmployees(RoleEmployeeQuery query) {
        if (query == null) {
            throw new BusinessException("查询参数不能为空");
        }
        if (query.getRoleId() == null) {
            throw new BusinessException("角色编号不能为空");
        }
        Long enterpriseId = currentEnterpriseId();
        requireRole(query.getRoleId(), enterpriseId);
        Page<RoleEmployeeVO> page = new Page<>(
                Math.max(1L, query.getPageIndex()),
                Math.min(Math.max(1L, query.getPageSize()), 100L));
        Page<RoleEmployeeVO> result = baseMapper.queryRoleEmployeesPage(page,
                query.getRoleId(),
                enterpriseId,
                query.getActualName(),
                query.getLoginName(),
                query.getPhone());
        return PageDTO.create(result);
    }

    /**
     * 批量添加员工到指定角色。
     * <p>
     * 一. 校验 DTO 和 roleId / employeeIds 非空
     * 二. 员工编号去空去重，同一请求内的重复编号只会写入一条
     * 三. 只保留真实存在、未删除、未离职的员工，避免写入脏关联
     * 四. 过滤掉已存在的关联后再批量插入（避免唯一键冲突）
     * </p>
     */
    @Transactional(rollbackFor = Exception.class)
    @Override
    public void addRoleEmployees(RoleEmployeeBatchDTO dto) {
        if (dto == null) {
            throw new BusinessException("参数不能为空");
        }
        if (dto.getRoleId() == null) {
            throw new BusinessException("角色编号不能为空");
        }
        if (dto.getEmployeeIds() == null || dto.getEmployeeIds().isEmpty()) {
            throw new BusinessException("员工编号集合不能为空");
        }

        // 一. 去空去重：null 元素无法写入 NOT NULL 列，重复元素会撞唯一键
        List<Long> employeeIds = dto.getEmployeeIds().stream()
                .filter(Objects::nonNull)
                .distinct()
                .collect(Collectors.toList());
        if (employeeIds.isEmpty()) {
            throw new BusinessException("员工编号集合不能为空");
        }

        Long enterpriseId = currentEnterpriseId();
        requireRole(dto.getRoleId(), enterpriseId);

        // 二. 校验员工真实存在、未删除、未离职且属于当前企业
        List<Long> validEmployeeIds = baseMapper.selectValidEmployeeIds(employeeIds, enterpriseId);
        Set<Long> validSet = (validEmployeeIds == null || validEmployeeIds.isEmpty())
                ? Collections.emptySet()
                : new HashSet<>(validEmployeeIds);
        List<Long> toAssignIds = employeeIds.stream()
                .filter(validSet::contains)
                .collect(Collectors.toList());
        if (toAssignIds.isEmpty()) {
            throw new BusinessException("员工不存在或已离职");
        }

        // 三. 查询该角色下已存在的员工关联，避免重复插入
        LambdaQueryWrapper<RoleEmployee> existWrapper = new LambdaQueryWrapper<>();
        existWrapper.eq(RoleEmployee::getRoleId, dto.getRoleId())
                .in(RoleEmployee::getEmployeeId, toAssignIds);
        List<RoleEmployee> existList = this.list(existWrapper);
        Set<Long> existEmployeeIds = (existList == null || existList.isEmpty())
                ? Collections.emptySet()
                : existList.stream().map(RoleEmployee::getEmployeeId).collect(Collectors.toSet());

        // 四. 过滤掉已存在的，构造待插入列表
        List<RoleEmployee> toSave = toAssignIds.stream()
                .filter(empId -> !existEmployeeIds.contains(empId))
                .map(empId -> {
                    RoleEmployee re = new RoleEmployee();
                    re.setRoleId(dto.getRoleId());
                    re.setEmployeeId(empId);
                    return re;
                })
                .collect(Collectors.toList());

        // 五. 批量插入
        if (!toSave.isEmpty()) {
            boolean saved = this.saveBatch(toSave);
            if (!saved) {
                throw new BusinessException("批量添加员工到角色失败");
            }
            permissionCacheEvictor.evictAfterCommit(toSave.stream()
                    .map(RoleEmployee::getEmployeeId)
                    .toList());
        }
    }

    /**
     * 批量移除指定角色下的员工。
     * <p>
     * 一. 校验 DTO 和 roleId / employeeIds 非空
     * 二. 构造 roleId + employeeIds 范围条件，一次性删除匹配的关联
     * 三. 幂等：员工本就不在该角色下时同样视为成功，不抛异常
     * </p>
     */
    @Transactional(rollbackFor = Exception.class)
    @Override
    public void removeRoleEmployees(RoleEmployeeBatchDTO dto) {
        if (dto == null) {
            throw new BusinessException("参数不能为空");
        }
        if (dto.getRoleId() == null) {
            throw new BusinessException("角色编号不能为空");
        }
        if (dto.getEmployeeIds() == null || dto.getEmployeeIds().isEmpty()) {
            throw new BusinessException("员工编号集合不能为空");
        }

        List<Long> employeeIds = dto.getEmployeeIds().stream()
                .filter(Objects::nonNull)
                .distinct()
                .toList();
        if (employeeIds.isEmpty()) {
            throw new BusinessException("员工编号集合不能为空");
        }
        requireRole(dto.getRoleId(), currentEnterpriseId());
        LambdaQueryWrapper<RoleEmployee> wrapper = new LambdaQueryWrapper<>();
        wrapper.eq(RoleEmployee::getRoleId, dto.getRoleId())
                .in(RoleEmployee::getEmployeeId, employeeIds);
        // 重复移除或员工本来就不在该角色下，删除影响行数为 0，按幂等语义直接返回成功
        this.remove(wrapper);
        permissionCacheEvictor.evictAfterCommit(employeeIds);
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
}
