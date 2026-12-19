package com.zeroone.star.employee.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.baomidou.mybatisplus.core.conditions.update.UpdateWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.employee.components.PasswordComponent;
import com.zeroone.star.employee.entity.Department;
import com.zeroone.star.employee.entity.Employee;
import com.zeroone.star.employee.entity.EmployeeMenu;
import com.zeroone.star.employee.entity.Role;
import com.zeroone.star.employee.entity.RoleEmployee;
import com.zeroone.star.project.exception.j1.BusinessException;
import com.zeroone.star.employee.mapper.DepartmentMapper;
import com.zeroone.star.employee.mapper.EmployeeMenuMapper;
import com.zeroone.star.employee.mapper.EmployeeMapper;
import com.zeroone.star.employee.mapper.RoleEmployeeMapper;
import com.zeroone.star.employee.mapper.RoleMapper;
import com.zeroone.star.employee.service.EmployeeService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.constant.RedisConstant;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.employee.EmployeeAddForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeBatchUpdateDepartmentForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeUpdateForm;
import com.zeroone.star.project.query.j1.employee.EmployeeQuery;
import com.zeroone.star.project.query.j1.employee.SortItem;
import com.zeroone.star.project.vo.j1.employee.EmployeeVO;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.data.redis.core.RedisTemplate;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.transaction.support.TransactionSynchronization;
import org.springframework.transaction.support.TransactionSynchronizationManager;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Deque;
import java.util.HashMap;
import java.util.HashSet;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Objects;
import java.util.Set;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：员工管理业务实现。
 * </p>
 * <p>
 * 设计说明：
 * 1. 员工表有逻辑删除，所有查询由 MyBatis-Plus 自动追加 deleted_flag = 0；
 * 2. 所有数据以当前登录用户的企业为边界，避免跨企业读写；
 * 3. 员工列表需要部门名和角色名，采用批量查询后内存组装，避免 N+1；
 * 4. 多表写操作（新增、修改、删除）使用事务，保证员工与角色关联一致。
 * </p>
 */
@Slf4j
@Service
public class EmployeeServiceImpl implements EmployeeService {

    /**
     * 新增员工和重置密码时使用的默认密码，可通过环境变量或配置中心覆盖。
     */
    @Value("${j1.employee.default-password:123456}")
    private String defaultPassword;

    /**
     * 新员工默认的数据范围等级：0 表示仅本人。
     */
    private static final int DEFAULT_DATA_SCOPE_LEVEL = 0;

    /**
     * 批量操作允许的最大员工数，与接口参数校验保持一致。
     */
    private static final int MAX_BATCH_SIZE = 99;

    /**
     * 单页最大查询数量，避免客户端通过超大 pageSize 造成数据库和内存压力。
     */
    private static final long MAX_PAGE_SIZE = 100L;

    /**
     * 单次查询允许的最大排序项数量。
     */
    private static final int MAX_SORT_ITEMS = 10;

    /**
     * 排序字段白名单。前端传入的 column 先映射为真实列名再拼 SQL，避免 SQL 注入。
     */
    private static final Map<String, String> SORT_COLUMN_MAP;

    static {
        Map<String, String> sortColumns = new HashMap<>();
        sortColumns.put("employee_id", "employee_id");
        sortColumns.put("login_name", "login_name");
        sortColumns.put("actual_name", "actual_name");
        sortColumns.put("phone", "phone");
        sortColumns.put("department_id", "department_id");
        sortColumns.put("create_time", "create_time");
        sortColumns.put("update_time", "update_time");
        sortColumns.put("disabled_flag", "disabled_flag");
        sortColumns.put("leave_flag", "leave_flag");
        SORT_COLUMN_MAP = Collections.unmodifiableMap(sortColumns);
    }

    @Resource
    private EmployeeMapper employeeMapper;

    @Resource
    private DepartmentMapper departmentMapper;

    @Resource
    private RoleMapper roleMapper;

    @Resource
    private RoleEmployeeMapper roleEmployeeMapper;

    @Resource
    private EmployeeMenuMapper employeeMenuMapper;

    @Resource
    private UserHolder userHolder;

    @Resource
    private PasswordComponent passwordComponent;

    @Resource
    private RedisTemplate<String, Object> redisTemplate;

    @Override
    public PageDTO<EmployeeVO> getEmployeePage(EmployeeQuery query) {
        if (query == null) {
            throw new BusinessException("查询条件不能为空");
        }
        long pageIndex = Math.max(query.getPageIndex(), 1);
        long pageSize = Math.min(Math.max(query.getPageSize(), 1), MAX_PAGE_SIZE);
        Long enterpriseId = currentEnterpriseId();

        // departmentId 表示“该部门及其所有下级”，departmentIdList 表示内部精确集合。
        List<Long> departmentIds = resolveDepartmentIds(query, enterpriseId);
        if (departmentIds != null && departmentIds.isEmpty()) {
            return emptyPage(pageIndex, pageSize);
        }
        // 角色不属于当前企业时直接返回空页，避免用其他企业的角色 ID 探测数据。
        if (query.getRoleId() != null && !roleExists(query.getRoleId(), enterpriseId)) {
            return emptyPage(pageIndex, pageSize);
        }

        QueryWrapper<Employee> wrapper = new QueryWrapper<>();
        applyFilters(wrapper, query, enterpriseId, departmentIds);
        applySort(wrapper, query.getSortItemList());

        Page<Employee> page = new Page<>(pageIndex, pageSize);
        page.setSearchCount(!Boolean.FALSE.equals(query.getSearchCount()));
        Page<Employee> result = employeeMapper.selectPage(page, wrapper);

        PageDTO<EmployeeVO> dto = new PageDTO<>();
        dto.setPageIndex(result.getCurrent());
        dto.setPageSize(result.getSize());
        dto.setTotal(result.getTotal());
        dto.setPages(result.getPages());
        dto.setRows(toEmployeeVOs(result.getRecords()));
        return dto;
    }

    @Override
    public EmployeeVO getEmployeeDetail(Long employeeId) {
        Long enterpriseId = currentEnterpriseId();
        Employee employee = requireEmployee(employeeId, enterpriseId);
        return toEmployeeVOs(List.of(employee)).get(0);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public String createEmployee(EmployeeAddForm employeeAddForm) {
        if (employeeAddForm == null) {
            throw new BusinessException("员工信息不能为空");
        }
        Long enterpriseId = currentEnterpriseId();
        String loginName = trimRequired(employeeAddForm.getLoginName(), "登录账号不能为空");
        String actualName = trimRequired(employeeAddForm.getActualName(), "员工姓名不能为空");
        String phone = trimRequired(employeeAddForm.getPhone(), "手机号不能为空");
        validateGender(employeeAddForm.getGender());

        validateDepartment(employeeAddForm.getDepartmentId(), enterpriseId);
        List<Long> roleIds = distinctIds(employeeAddForm.getRoleIdList());
        validateRoles(roleIds, enterpriseId);
        assertLoginNameAvailable(loginName, enterpriseId, null);

        Employee employee = new Employee();
        employee.setLoginName(loginName);
        employee.setLoginPwd(passwordComponent.encode(defaultPassword));
        employee.setActualName(actualName);
        employee.setGender(employeeAddForm.getGender() == null ? 0 : employeeAddForm.getGender());
        employee.setPhone(phone);
        employee.setDepartmentId(employeeAddForm.getDepartmentId());
        employee.setEnterpriseId(enterpriseId);
        employee.setDataScopeLevel(DEFAULT_DATA_SCOPE_LEVEL);
        employee.setLastEditPwdDate(LocalDateTime.now());
        employee.setDisabledFlag(toFlag(employeeAddForm.getDisabledFlag()));
        employee.setLeaveFlag(toFlag(employeeAddForm.getLeaveFlag()));
        employee.setDeletedFlag(0);
        employee.setAdministratorFlag(0);
        if (employeeMapper.insert(employee) != 1) {
            throw new BusinessException("新增员工失败");
        }

        saveRoleRelations(employee.getEmployeeId(), roleIds);
        return defaultPassword;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public String updateEmployee(EmployeeUpdateForm employeeUpdateForm) {
        if (employeeUpdateForm == null || employeeUpdateForm.getEmployeeId() == null) {
            throw new BusinessException("员工ID不能为空");
        }
        Long employeeId = employeeUpdateForm.getEmployeeId();
        Long enterpriseId = currentEnterpriseId();
        Employee existing = requireEmployee(employeeId, enterpriseId);

        String loginName = trimRequired(employeeUpdateForm.getLoginName(), "登录账号不能为空");
        String actualName = trimRequired(employeeUpdateForm.getActualName(), "员工姓名不能为空");
        String phone = trimRequired(employeeUpdateForm.getPhone(), "手机号不能为空");
        validateGender(employeeUpdateForm.getGender());

        validateDepartment(employeeUpdateForm.getDepartmentId(), enterpriseId);
        assertLoginNameAvailable(loginName, enterpriseId, employeeId);

        Employee employee = new Employee();
        employee.setEmployeeId(employeeId);
        employee.setLoginName(loginName);
        employee.setActualName(actualName);
        // gender 允许不传；不传时保留旧值，避免把已有性别覆盖成 0。
        employee.setGender(employeeUpdateForm.getGender() == null
                ? existing.getGender() : employeeUpdateForm.getGender());
        employee.setPhone(phone);
        employee.setDepartmentId(employeeUpdateForm.getDepartmentId());
        employee.setDisabledFlag(toFlag(employeeUpdateForm.getDisabledFlag()));
        employee.setLeaveFlag(toFlag(employeeUpdateForm.getLeaveFlag()));
        if (employeeMapper.updateById(employee) != 1) {
            throw new BusinessException("修改员工失败");
        }

        // roleIdList 为 null 表示本次不调整角色；传空列表表示清空角色。
        if (employeeUpdateForm.getRoleIdList() != null) {
            List<Long> roleIds = distinctIds(employeeUpdateForm.getRoleIdList());
            validateRoles(roleIds, enterpriseId);
            replaceRoleRelations(employeeId, roleIds);
        }
        evictUserPermissionCacheAfterCommit(List.of(employeeId));
        return String.valueOf(employeeId);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public String removeBatchByIds(List<Long> employeeIdList) {
        List<Long> employeeIds = distinctIds(employeeIdList);
        if (employeeIds.isEmpty()) {
            throw new BusinessException("请选择要删除的员工");
        }
        if (employeeIds.size() > MAX_BATCH_SIZE) {
            throw new BusinessException("一次最多删除99名员工");
        }
        Long enterpriseId = currentEnterpriseId();

        // 先确认所有 ID 都属于当前企业，避免部分删除造成静默忽略。
        List<Employee> employees = employeeMapper.selectList(new QueryWrapper<Employee>()
                .eq("enterprise_id", enterpriseId)
                .in("employee_id", employeeIds));
        if (employees.size() != employeeIds.size()) {
            throw new BusinessException("部分员工不存在或不属于当前企业");
        }

        // Employee 上有 @TableLogic，deleteByIds 会生成 UPDATE ... SET deleted_flag = 1。
        if (employeeMapper.deleteByIds(employeeIds) <= 0) {
            throw new BusinessException("删除员工失败");
        }
        // 员工删除后，角色关联没有保留意义，一并清理，避免留下悬空关联。
        roleEmployeeMapper.delete(new QueryWrapper<RoleEmployee>().in("employee_id", employeeIds));
        employeeMenuMapper.delete(new LambdaQueryWrapper<EmployeeMenu>()
                .in(EmployeeMenu::getEmployeeId, employeeIds));
        evictUserPermissionCacheAfterCommit(employeeIds);
        return "删除成功";
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public String resetPassword(Long employeeId) {
        Long enterpriseId = currentEnterpriseId();
        requireEmployee(employeeId, enterpriseId);

        Employee employee = new Employee();
        employee.setEmployeeId(employeeId);
        employee.setLoginPwd(passwordComponent.encode(defaultPassword));
        employee.setLastEditPwdDate(LocalDateTime.now());
        if (employeeMapper.updateById(employee) != 1) {
            throw new BusinessException("重置密码失败");
        }
        evictUserPermissionCacheAfterCommit(List.of(employeeId));
        return defaultPassword;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public String updateDisableStatus(Long employeeId) {
        Long enterpriseId = currentEnterpriseId();
        Employee employee = requireEmployee(employeeId, enterpriseId);
        int currentFlag = employee.getDisabledFlag() == null ? 0 : employee.getDisabledFlag();
        int targetFlag = currentFlag == 1 ? 0 : 1;

        Employee update = new Employee();
        update.setEmployeeId(employeeId);
        update.setDisabledFlag(targetFlag);
        if (employeeMapper.updateById(update) != 1) {
            throw new BusinessException("修改员工状态失败");
        }
        evictUserPermissionCacheAfterCommit(List.of(employeeId));
        return targetFlag == 1 ? "禁用成功" : "启用成功";
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public String updateDepartmentBatch(EmployeeBatchUpdateDepartmentForm batchUpdateDepartmentForm) {
        if (batchUpdateDepartmentForm == null) {
            throw new BusinessException("批量调部门参数不能为空");
        }
        List<Long> employeeIds = distinctIds(batchUpdateDepartmentForm.getEmployeeIdList());
        if (employeeIds.isEmpty()) {
            throw new BusinessException("请选择要调整部门的员工");
        }
        if (employeeIds.size() > MAX_BATCH_SIZE) {
            throw new BusinessException("一次最多调整99名员工");
        }
        Long enterpriseId = currentEnterpriseId();
        validateDepartment(batchUpdateDepartmentForm.getDepartmentId(), enterpriseId);

        // 逐个校验归属，避免把其他企业的员工调到当前企业部门。
        List<Employee> employees = employeeMapper.selectList(new QueryWrapper<Employee>()
                .eq("enterprise_id", enterpriseId)
                .in("employee_id", employeeIds));
        if (employees.size() != employeeIds.size()) {
            throw new BusinessException("部分员工不存在或不属于当前企业");
        }

        int affected = employeeMapper.update(null, new UpdateWrapper<Employee>()
                .set("department_id", batchUpdateDepartmentForm.getDepartmentId())
                .eq("enterprise_id", enterpriseId)
                .in("employee_id", employeeIds));
        if (affected != employeeIds.size()) {
            throw new BusinessException("调整员工部门失败");
        }
        evictUserPermissionCacheAfterCommit(employeeIds);
        return "调整成功";
    }

    /**
     * 取当前登录用户的企业 ID，作为所有员工数据操作的租户边界。
     */
    private Long currentEnterpriseId() {
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser == null || currentUser.getEnterpriseId() == null) {
            throw new BusinessException("登录信息已失效，请重新登录");
        }
        return currentUser.getEnterpriseId();
    }

    /**
     * 查询员工，并确认其属于当前企业。
     */
    private Employee requireEmployee(Long employeeId, Long enterpriseId) {
        if (employeeId == null) {
            throw new BusinessException("员工ID不能为空");
        }
        Employee employee = employeeMapper.selectOne(new QueryWrapper<Employee>()
                .eq("employee_id", employeeId)
                .eq("enterprise_id", enterpriseId));
        if (employee == null) {
            throw new BusinessException("员工不存在或不属于当前企业");
        }
        return employee;
    }

    /**
     * 校验部门存在且属于当前企业。
     */
    private void validateDepartment(Long departmentId, Long enterpriseId) {
        if (departmentId == null) {
            throw new BusinessException("部门ID不能为空");
        }
        Long count = departmentMapper.selectCount(new QueryWrapper<Department>()
                .eq("department_id", departmentId)
                .eq("enterprise_id", enterpriseId));
        if (count == null || count == 0) {
            throw new BusinessException("部门不存在或不属于当前企业");
        }
    }

    /**
     * 校验角色全部存在且属于当前企业。
     */
    private void validateRoles(List<Long> roleIds, Long enterpriseId) {
        if (roleIds == null || roleIds.isEmpty()) {
            return;
        }
        Long count = roleMapper.selectCount(new QueryWrapper<Role>()
                .eq("enterprise_id", enterpriseId)
                .in("role_id", roleIds));
        if (count == null || count.intValue() != roleIds.size()) {
            throw new BusinessException("部分角色不存在或不属于当前企业");
        }
    }

    /**
     * 登录名在同一企业内唯一。数据库没有唯一索引，这里做应用层兜底。
     */
    private void assertLoginNameAvailable(String loginName, Long enterpriseId, Long excludeEmployeeId) {
        QueryWrapper<Employee> wrapper = new QueryWrapper<Employee>()
                .eq("enterprise_id", enterpriseId)
                .eq("login_name", loginName);
        if (excludeEmployeeId != null) {
            wrapper.ne("employee_id", excludeEmployeeId);
        }
        Long count = employeeMapper.selectCount(wrapper);
        if (count != null && count > 0) {
            throw new BusinessException("登录账号已存在");
        }
    }

    /**
     * 计算部门查询范围：
     * 1. departmentId 传入时，返回该部门及全部下级部门；
     * 2. departmentIdList 传入时，只取其中属于当前企业的部门，作为精确集合；
     * 3. 两者都没传时返回 null，表示不限制部门。
     */
    private List<Long> resolveDepartmentIds(EmployeeQuery query, Long enterpriseId) {
        Long requestedId = query.getDepartmentId();
        List<Long> requestedIds = query.getDepartmentIdList();
        if (requestedId == null && (requestedIds == null || requestedIds.isEmpty())) {
            return null;
        }

        List<Department> departments = departmentMapper.selectList(
                new QueryWrapper<Department>().eq("enterprise_id", enterpriseId));
        Set<Long> validIds = new HashSet<>();
        Map<Long, List<Long>> childrenMap = new HashMap<>();
        for (Department department : departments) {
            validIds.add(department.getDepartmentId());
            if (department.getParentId() != null) {
                childrenMap.computeIfAbsent(department.getParentId(), key -> new ArrayList<>())
                        .add(department.getDepartmentId());
            }
        }

        Set<Long> result = new LinkedHashSet<>();
        if (requestedId != null && validIds.contains(requestedId)) {
            collectSubtree(requestedId, childrenMap, result);
        }
        if (requestedIds != null) {
            for (Long id : requestedIds) {
                if (id != null && validIds.contains(id)) {
                    result.add(id);
                }
            }
        }
        return new ArrayList<>(result);
    }

    /**
     * 从根部门开始按层遍历，收集自身及全部下级部门 ID。使用 visited 集合防止脏数据形成环。
     */
    private void collectSubtree(Long rootId, Map<Long, List<Long>> childrenMap, Set<Long> result) {
        Deque<Long> queue = new ArrayDeque<>();
        queue.add(rootId);
        while (!queue.isEmpty()) {
            Long current = queue.poll();
            if (!result.add(current)) {
                continue;
            }
            List<Long> children = childrenMap.get(current);
            if (children != null) {
                queue.addAll(children);
            }
        }
    }

    /**
     * 拼装列表查询条件。enterprise_id 是必须条件，其余条件按是否传入动态追加。
     */
    private void applyFilters(QueryWrapper<Employee> wrapper, EmployeeQuery query,
                              Long enterpriseId, List<Long> departmentIds) {
        wrapper.eq("enterprise_id", enterpriseId);
        if (StringUtils.hasText(query.getKeyword())) {
            String keyword = query.getKeyword().trim();
            wrapper.and(w -> w.like("actual_name", keyword)
                    .or().like("phone", keyword)
                    .or().like("login_name", keyword));
        }
        if (departmentIds != null && !departmentIds.isEmpty()) {
            wrapper.in("department_id", departmentIds);
        }
        if (query.getDisabledFlag() != null) {
            wrapper.eq("disabled_flag", toFlag(query.getDisabledFlag()));
        }
        if (query.getLeaveFlag() != null) {
            wrapper.eq("leave_flag", toFlag(query.getLeaveFlag()));
        }
        if (query.getEmployeeIdList() != null && !query.getEmployeeIdList().isEmpty()) {
            wrapper.in("employee_id", query.getEmployeeIdList());
        }
        if (query.getRoleId() != null) {
            // 用 EXISTS 而不是 JOIN，避免角色关联一对多导致员工重复行。
            wrapper.apply("EXISTS (SELECT 1 FROM t_role_employee re "
                    + "WHERE re.employee_id = t_employee.employee_id AND re.role_id = {0})", query.getRoleId());
        }
    }

    /**
     * 追加排序条件。只允许白名单字段，未传排序时按创建时间倒序。
     */
    private void applySort(QueryWrapper<Employee> wrapper, List<SortItem> sortItems) {
        boolean applied = false;
        int count = 0;
        if (sortItems != null) {
            for (SortItem item : sortItems) {
                if (item == null || !StringUtils.hasText(item.getColumn())) {
                    continue;
                }
                String column = SORT_COLUMN_MAP.get(item.getColumn().trim());
                if (column == null) {
                    continue;
                }
                wrapper.orderBy(true, Boolean.TRUE.equals(item.getIsAsc()), column);
                applied = true;
                count++;
                if (count >= MAX_SORT_ITEMS) {
                    break;
                }
            }
        }
        if (!applied) {
            wrapper.orderByDesc("create_time");
        }
    }

    /**
     * 批量补齐部门名和角色信息，再转换成 VO。固定三次批量查询，避免逐行查询。
     */
    private List<EmployeeVO> toEmployeeVOs(List<Employee> employees) {
        if (employees == null || employees.isEmpty()) {
            return new ArrayList<>();
        }

        Set<Long> departmentIds = employees.stream()
                .map(Employee::getDepartmentId)
                .filter(Objects::nonNull)
                .collect(Collectors.toSet());
        Map<Long, String> departmentNames = new HashMap<>();
        if (!departmentIds.isEmpty()) {
            for (Department department : departmentMapper.selectByIds(departmentIds)) {
                departmentNames.put(department.getDepartmentId(), department.getName());
            }
        }

        Set<Long> employeeIds = employees.stream()
                .map(Employee::getEmployeeId)
                .filter(Objects::nonNull)
                .collect(Collectors.toSet());
        List<RoleEmployee> relations = employeeIds.isEmpty()
                ? new ArrayList<>()
                : roleEmployeeMapper.selectList(new QueryWrapper<RoleEmployee>()
                .in("employee_id", employeeIds));

        Map<Long, List<Long>> roleIdsByEmployee = new HashMap<>();
        Set<Long> roleIds = new HashSet<>();
        for (RoleEmployee relation : relations) {
            roleIdsByEmployee.computeIfAbsent(relation.getEmployeeId(), key -> new ArrayList<>())
                    .add(relation.getRoleId());
            roleIds.add(relation.getRoleId());
        }

        Map<Long, String> roleNames = new HashMap<>();
        if (!roleIds.isEmpty()) {
            for (Role role : roleMapper.selectByIds(roleIds)) {
                roleNames.put(role.getRoleId(), role.getRoleName());
            }
        }

        List<EmployeeVO> rows = new ArrayList<>(employees.size());
        for (Employee employee : employees) {
            EmployeeVO vo = new EmployeeVO();
            vo.setEmployeeId(employee.getEmployeeId());
            vo.setLoginName(employee.getLoginName());
            vo.setGender(employee.getGender());
            vo.setActualName(employee.getActualName());
            vo.setPhone(employee.getPhone());
            vo.setDepartmentId(employee.getDepartmentId());
            vo.setLeaveFlag(toBoolean(employee.getLeaveFlag()));
            vo.setDisabledFlag(toBoolean(employee.getDisabledFlag()));
            vo.setAdministratorFlag(toBoolean(employee.getAdministratorFlag()));
            vo.setDepartmentName(departmentNames.get(employee.getDepartmentId()));
            vo.setEnterpriseId(employee.getEnterpriseId());
            vo.setCreateTime(employee.getCreateTime());

            List<Long> employeeRoleIds = roleIdsByEmployee.getOrDefault(employee.getEmployeeId(), new ArrayList<>());
            vo.setRoleIdList(employeeRoleIds);
            List<String> employeeRoleNames = new ArrayList<>(employeeRoleIds.size());
            for (Long roleId : employeeRoleIds) {
                String roleName = roleNames.get(roleId);
                if (roleName != null) {
                    employeeRoleNames.add(roleName);
                }
            }
            vo.setRoleNameList(employeeRoleNames);
            rows.add(vo);
        }
        return rows;
    }

    /**
     * 逐条保存员工与角色的关联。
     */
    private void saveRoleRelations(Long employeeId, List<Long> roleIds) {
        for (Long roleId : roleIds) {
            RoleEmployee relation = new RoleEmployee();
            relation.setEmployeeId(employeeId);
            relation.setRoleId(roleId);
            if (roleEmployeeMapper.insert(relation) != 1) {
                throw new BusinessException("保存员工角色关系失败");
            }
        }
    }

    /**
     * 先清空员工已有角色，再写入新角色。空列表表示清空。
     */
    private void replaceRoleRelations(Long employeeId, List<Long> roleIds) {
        roleEmployeeMapper.delete(new QueryWrapper<RoleEmployee>().eq("employee_id", employeeId));
        saveRoleRelations(employeeId, roleIds);
    }

    /**
     * 判断角色是否存在且属于当前企业。
     */
    private boolean roleExists(Long roleId, Long enterpriseId) {
        if (roleId == null) {
            return false;
        }
        Long count = roleMapper.selectCount(new QueryWrapper<Role>()
                .eq("role_id", roleId)
                .eq("enterprise_id", enterpriseId));
        return count != null && count > 0;
    }

    /**
     * 去重并过滤 null，避免批量 IN 查询出现空值。
     */
    private List<Long> distinctIds(List<Long> ids) {
        if (ids == null || ids.isEmpty()) {
            return new ArrayList<>();
        }
        return new ArrayList<>(ids.stream()
                .filter(Objects::nonNull)
                .collect(Collectors.toCollection(LinkedHashSet::new)));
    }

    /**
     * 必填文本去空格校验。
     */
    private String trimRequired(String value, String message) {
        if (!StringUtils.hasText(value)) {
            throw new BusinessException(message);
        }
        return value.trim();
    }

    /**
     * 性别只允许 0 男、1 女、2 其它。
     */
    private void validateGender(Integer gender) {
        if (gender != null && (gender < 0 || gender > 2)) {
            throw new BusinessException("性别只能是0男、1女、2其它");
        }
    }

    /**
     * Boolean 转数据库 tinyint 标志。
     */
    private int toFlag(Boolean value) {
        return Boolean.TRUE.equals(value) ? 1 : 0;
    }

    /**
     * 数据库 tinyint 标志转 Boolean。
     */
    private boolean toBoolean(Integer value) {
        return value != null && value == 1;
    }

    /**
     * 构造空分页结果。
     */
    private PageDTO<EmployeeVO> emptyPage(long pageIndex, long pageSize) {
        PageDTO<EmployeeVO> dto = new PageDTO<>();
        dto.setPageIndex(pageIndex);
        dto.setPageSize(pageSize);
        dto.setTotal(0L);
        dto.setPages(0L);
        dto.setRows(new ArrayList<>());
        return dto;
    }

    /**
     * 在事务提交后清理用户权限缓存，避免回滚时提前删除缓存。
     */
    private void evictUserPermissionCacheAfterCommit(List<Long> employeeIds) {
        if (employeeIds == null || employeeIds.isEmpty()) {
            return;
        }
        List<Long> targetIds = distinctIds(employeeIds);
        Runnable eviction = () -> targetIds.forEach(this::evictUserPermissionCache);
        if (!TransactionSynchronizationManager.isSynchronizationActive()) {
            eviction.run();
            return;
        }
        TransactionSynchronizationManager.registerSynchronization(new TransactionSynchronization() {
            @Override
            public void afterCommit() {
                eviction.run();
            }
        });
    }

    private void evictUserPermissionCache(Long employeeId) {
        try {
            redisTemplate.delete(RedisConstant.USER_INFO_PREFIX + employeeId);
        } catch (Exception e) {
            log.warn("清理员工权限缓存失败，employeeId={}", employeeId, e);
        }
    }
}
