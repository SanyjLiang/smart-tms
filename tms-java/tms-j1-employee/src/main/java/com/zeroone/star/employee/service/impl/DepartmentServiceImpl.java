package com.zeroone.star.employee.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.zeroone.star.employee.entity.Department;
import com.zeroone.star.employee.entity.Employee;
import com.zeroone.star.project.exception.j1.BusinessException;
import com.zeroone.star.employee.mapper.DepartmentMapper;
import com.zeroone.star.employee.mapper.EmployeeMapper;
import com.zeroone.star.employee.service.DepartmentService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j1.employee.DepartmentAddForm;
import com.zeroone.star.project.dto.j1.employee.DepartmentUpdateForm;
import com.zeroone.star.project.vo.j1.employee.DepartmentTreeVO;
import com.zeroone.star.project.vo.j1.employee.DepartmentVO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Set;

/**
 * <p>
 * 描述：组织结构-部门管理服务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Service
public class DepartmentServiceImpl implements DepartmentService {

    /**
     * 顶级部门的父级ID
     */
    private static final long ROOT_PARENT_ID = 0L;

    /**
     * 部门最大层级，用于防止脏数据导致死循环
     */
    private static final int MAX_DEPARTMENT_DEPTH = 100;

    @Resource
    private DepartmentMapper departmentMapper;

    @Resource
    private EmployeeMapper employeeMapper;

    @Resource
    private UserHolder userHolder;

    @Override
    @Transactional(readOnly = true)
    public List<DepartmentTreeVO> getDepartmentTree(String departmentName) {
        Long enterpriseId = getCurrentEnterpriseId();
        List<DepartmentTreeVO> allDepartments = departmentMapper.selectDepartmentList(enterpriseId);
        if (allDepartments.isEmpty()) {
            return new ArrayList<>();
        }

        Set<Long> allDepartmentIds = new HashSet<>();
        for (DepartmentTreeVO department : allDepartments) {
            allDepartmentIds.add(department.getDepartmentId());
            department.setChildren(new ArrayList<>());
        }

        // 按父级ID分组，供后续挂载子部门
        Map<Long, List<DepartmentTreeVO>> childrenMap = new HashMap<>();
        for (DepartmentTreeVO department : allDepartments) {
            Long parentId = normalizeParentId(department.getParentId());
            childrenMap.computeIfAbsent(parentId, key -> new ArrayList<>()).add(department);
        }

        // 父级为0或父级不属于当前企业（脏数据）的部门作为根节点展示
        List<DepartmentTreeVO> roots = new ArrayList<>();
        for (DepartmentTreeVO department : allDepartments) {
            Long parentId = normalizeParentId(department.getParentId());
            if (parentId == ROOT_PARENT_ID || !allDepartmentIds.contains(parentId)) {
                roots.add(department);
            }
            List<DepartmentTreeVO> children = childrenMap.get(department.getDepartmentId());
            department.setChildren(children == null ? new ArrayList<>() : children);
        }

        // 计算每个节点自身及所有递归子部门的ID集合（基于完整部门数据，不受名称筛选影响）
        for (DepartmentTreeVO root : roots) {
            fillSelfAndAllChildrenIds(root);
        }

        List<DepartmentTreeVO> result = roots;
        if (StringUtils.hasText(departmentName)) {
            result = filterByDepartmentName(roots, departmentName.trim());
        }
        // 设置同级节点的前后关系
        fillSiblingLinks(result);
        return result;
    }

    @Override
    @Transactional(readOnly = true)
    public DepartmentVO getDepartmentById(Long departmentId) {
        Long enterpriseId = getCurrentEnterpriseId();
        DepartmentVO department = departmentMapper.selectDepartmentDetail(departmentId, enterpriseId);
        if (department == null) {
            throw new BusinessException("部门不存在");
        }
        return department;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public String createDepartment(DepartmentAddForm createDTO) {
        if (createDTO == null) {
            throw new BusinessException("部门信息不能为空");
        }
        if (!StringUtils.hasText(createDTO.getName())) {
            throw new BusinessException("部门名称不能为空");
        }
        if (createDTO.getSort() == null) {
            throw new BusinessException("部门排序不能为空");
        }
        Long enterpriseId = getCurrentEnterpriseId();
        Long parentId = normalizeParentId(createDTO.getParentId());
        checkParentDepartment(null, parentId, enterpriseId);
        checkManager(createDTO.getManagerId(), enterpriseId);

        Department department = new Department();
        department.setName(createDTO.getName().trim());
        department.setManagerId(createDTO.getManagerId());
        department.setParentId(parentId);
        department.setEnterpriseId(enterpriseId);
        department.setSort(createDTO.getSort());
        LocalDateTime now = LocalDateTime.now();
        department.setCreateTime(now);
        department.setUpdateTime(now);
        if (departmentMapper.insert(department) != 1) {
            throw new BusinessException("新增部门失败");
        }
        return "新增成功";
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public String updateDepartment(DepartmentUpdateForm updateDTO) {
        if (updateDTO == null) {
            throw new BusinessException("部门信息不能为空");
        }
        if (!StringUtils.hasText(updateDTO.getName())) {
            throw new BusinessException("部门名称不能为空");
        }
        if (updateDTO.getSort() == null) {
            throw new BusinessException("部门排序不能为空");
        }
        Long enterpriseId = getCurrentEnterpriseId();
        Long departmentId = updateDTO.getDepartmentId();
        Department existing = departmentMapper.selectById(departmentId);
        if (existing == null || !enterpriseId.equals(existing.getEnterpriseId())) {
            throw new BusinessException("部门不存在");
        }

        Long parentId = updateDTO.getParentId();
        if (parentId == null) {
            throw new BusinessException("上级部门不能为空");
        }
        parentId = normalizeParentId(parentId);
        checkParentDepartment(departmentId, parentId, enterpriseId);
        checkManager(updateDTO.getManagerId(), enterpriseId);

        Department department = new Department();
        department.setDepartmentId(departmentId);
        department.setName(updateDTO.getName().trim());
        department.setManagerId(updateDTO.getManagerId());
        department.setParentId(parentId);
        department.setEnterpriseId(enterpriseId);
        department.setSort(updateDTO.getSort());
        department.setUpdateTime(LocalDateTime.now());
        if (departmentMapper.updateDepartment(department) == 0) {
            throw new BusinessException("部门不存在");
        }
        return "修改成功";
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public String deleteDepartment(Long departmentId) {
        Long enterpriseId = getCurrentEnterpriseId();
        Department department = departmentMapper.selectById(departmentId);
        if (department == null || !enterpriseId.equals(department.getEnterpriseId())) {
            throw new BusinessException("部门不存在");
        }
        if (departmentMapper.countChildDepartments(departmentId, enterpriseId) > 0) {
            throw new BusinessException("该部门下存在子部门，无法删除");
        }
        if (departmentMapper.countUndeletedEmployees(departmentId, enterpriseId) > 0) {
            throw new BusinessException("该部门下存在未删除员工，无法删除");
        }
        if (departmentMapper.deleteById(departmentId) != 1) {
            throw new BusinessException("删除部门失败");
        }
        return "删除成功";
    }

    /**
     * 校验上级部门是否合法：必须存在、属于当前企业，且不能是当前部门自身或其下级部门
     * @param departmentId 当前部门ID，新增部门时传 null
     * @param parentId     上级部门ID
     * @param enterpriseId 企业ID
     */
    private void checkParentDepartment(Long departmentId, Long parentId, Long enterpriseId) {
        if (parentId == ROOT_PARENT_ID) {
            return;
        }
        if (parentId.equals(departmentId)) {
            throw new BusinessException("上级部门不能是当前部门");
        }
        Long currentParentId = parentId;
        int depth = 0;
        while (currentParentId != null && currentParentId != ROOT_PARENT_ID) {
            if (currentParentId.equals(departmentId)) {
                throw new BusinessException("上级部门不能是当前部门的下级部门");
            }
            Department parent = departmentMapper.selectById(currentParentId);
            if (parent == null || !enterpriseId.equals(parent.getEnterpriseId())) {
                throw new BusinessException("上级部门不存在");
            }
            currentParentId = parent.getParentId();
            if (++depth > MAX_DEPARTMENT_DEPTH) {
                throw new BusinessException("部门层级超过最大限制");
            }
        }
    }

    /**
     * 校验部门负责人存在且属于当前企业
     * @param managerId    负责人员工ID，可为空
     * @param enterpriseId 企业ID
     */
    private void checkManager(Long managerId, Long enterpriseId) {
        if (managerId == null) {
            return;
        }
        Long count = employeeMapper.selectCount(new QueryWrapper<Employee>()
                .eq("employee_id", managerId)
                .eq("enterprise_id", enterpriseId));
        if (count == null || count == 0) {
            throw new BusinessException("部门负责人不存在或不属于当前企业");
        }
    }

    /**
     * 递归计算节点自身及所有子部门的ID集合
     * @param department 部门节点
     * @return 当前节点及所有递归子部门的ID集合
     */
    private List<Long> fillSelfAndAllChildrenIds(DepartmentTreeVO department) {
        List<Long> idList = new ArrayList<>();
        idList.add(department.getDepartmentId());
        for (DepartmentTreeVO child : department.getChildren()) {
            idList.addAll(fillSelfAndAllChildrenIds(child));
        }
        department.setSelfAndAllChildrenIdList(idList);
        return idList;
    }

    /**
     * 按部门名称筛选部门树，保留命中节点及其所有上级部门
     * @param departments    部门树节点集合
     * @param departmentName 部门名称关键字
     * @return 筛选后的部门树
     */
    private List<DepartmentTreeVO> filterByDepartmentName(List<DepartmentTreeVO> departments, String departmentName) {
        String keyword = departmentName.toLowerCase(Locale.ROOT);
        List<DepartmentTreeVO> matchedDepartments = new ArrayList<>();
        for (DepartmentTreeVO department : departments) {
            List<DepartmentTreeVO> matchedChildren = filterByDepartmentName(department.getChildren(), departmentName);
            boolean matched = department.getName() != null
                    && department.getName().toLowerCase(Locale.ROOT).contains(keyword);
            if (matched || !matchedChildren.isEmpty()) {
                department.setChildren(matchedChildren);
                matchedDepartments.add(department);
            }
        }
        return matchedDepartments;
    }

    /**
     * 按排序值排序同级节点，并设置每个节点的上一个、下一个同级节点ID
     * @param departments 同级部门节点集合
     */
    private void fillSiblingLinks(List<DepartmentTreeVO> departments) {
        if (departments == null || departments.isEmpty()) {
            return;
        }
        departments.sort(Comparator
                .comparing(DepartmentTreeVO::getSort, Comparator.nullsLast(Integer::compareTo))
                .thenComparing(DepartmentTreeVO::getDepartmentId, Comparator.nullsLast(Long::compareTo)));
        for (int i = 0; i < departments.size(); i++) {
            DepartmentTreeVO department = departments.get(i);
            department.setPreId(i > 0 ? departments.get(i - 1).getDepartmentId() : null);
            department.setNextId(i < departments.size() - 1 ? departments.get(i + 1).getDepartmentId() : null);
            fillSiblingLinks(department.getChildren());
        }
    }

    /**
     * 获取当前登录用户所属企业ID
     * @return 企业ID
     */
    private Long getCurrentEnterpriseId() {
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser == null || currentUser.getEnterpriseId() == null) {
            throw new BusinessException("未获取到当前登录企业信息，请重新登录");
        }
        return currentUser.getEnterpriseId();
    }

    /**
     * 顶级部门的父级ID统一转换为0
     * @param parentId 原始父级ID
     * @return 规范化后的父级ID
     */
    private Long normalizeParentId(Long parentId) {
        return parentId == null ? ROOT_PARENT_ID : parentId;
    }
}
