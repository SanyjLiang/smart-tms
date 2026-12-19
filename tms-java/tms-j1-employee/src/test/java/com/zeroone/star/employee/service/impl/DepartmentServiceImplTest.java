package com.zeroone.star.employee.service.impl;

import com.zeroone.star.employee.entity.Department;
import com.zeroone.star.project.exception.j1.BusinessException;
import com.zeroone.star.employee.mapper.DepartmentMapper;
import com.zeroone.star.employee.mapper.EmployeeMapper;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j1.employee.DepartmentAddForm;
import com.zeroone.star.project.dto.j1.employee.DepartmentUpdateForm;
import com.zeroone.star.project.vo.j1.employee.DepartmentTreeVO;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.mockito.ArgumentCaptor;
import org.springframework.test.util.ReflectionTestUtils;

import java.util.ArrayList;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.mock;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

/**
 * <p>
 * 描述：部门管理服务单元测试，覆盖建树、名称筛选、成环校验、删除前置校验和负责人归属校验。
 * </p>
 *
 * @author gffish
 * @version 1.0.0
 */
class DepartmentServiceImplTest {

    private static final long ENTERPRISE_ID = 1L;

    private DepartmentMapper departmentMapper;
    private EmployeeMapper employeeMapper;
    private DepartmentServiceImpl departmentService;

    @BeforeEach
    void setUp() {
        departmentMapper = mock(DepartmentMapper.class);
        employeeMapper = mock(EmployeeMapper.class);
        UserHolder userHolder = mock(UserHolder.class);
        when(userHolder.getCurrentUser())
                .thenReturn(UserDTO.builder().enterpriseId(ENTERPRISE_ID).build());
        departmentService = new DepartmentServiceImpl();
        ReflectionTestUtils.setField(departmentService, "departmentMapper", departmentMapper);
        ReflectionTestUtils.setField(departmentService, "employeeMapper", employeeMapper);
        ReflectionTestUtils.setField(departmentService, "userHolder", userHolder);
    }

    @Test
    @DisplayName("部门树按排序值构建层级并设置同级前后关系")
    void getDepartmentTreeBuildsHierarchyAndSiblingLinks() {
        when(departmentMapper.selectDepartmentList(ENTERPRISE_ID)).thenReturn(newDepartments());

        List<DepartmentTreeVO> tree = departmentService.getDepartmentTree(null);

        assertEquals(2, tree.size());
        assertEquals(11L, tree.get(0).getDepartmentId());
        assertEquals(10L, tree.get(1).getDepartmentId());
        assertNull(tree.get(0).getPreId());
        assertEquals(10L, tree.get(0).getNextId());
        assertEquals(11L, tree.get(1).getPreId());
        assertNull(tree.get(1).getNextId());

        DepartmentTreeVO root = tree.get(1);
        assertEquals(1, root.getChildren().size());
        assertEquals(12L, root.getChildren().get(0).getDepartmentId());
        assertEquals(List.of(10L, 12L), root.getSelfAndAllChildrenIdList());
        assertEquals(List.of(12L), root.getChildren().get(0).getSelfAndAllChildrenIdList());
    }

    @Test
    @DisplayName("按名称筛选时保留命中节点的上级部门")
    void getDepartmentTreeKeepsAncestorsWhenFiltering() {
        when(departmentMapper.selectDepartmentList(ENTERPRISE_ID)).thenReturn(newDepartments());

        List<DepartmentTreeVO> tree = departmentService.getDepartmentTree("调度");

        assertEquals(1, tree.size());
        DepartmentTreeVO root = tree.get(0);
        assertEquals(10L, root.getDepartmentId());
        assertEquals(1, root.getChildren().size());
        assertEquals(12L, root.getChildren().get(0).getDepartmentId());
    }

    @Test
    @DisplayName("父级不在当前企业的部门作为根节点展示")
    void getDepartmentTreeTreatsForeignParentAsRoot() {
        DepartmentTreeVO orphan = department(20L, 99L, "外部挂载", 0);
        when(departmentMapper.selectDepartmentList(ENTERPRISE_ID)).thenReturn(List.of(orphan));

        List<DepartmentTreeVO> tree = departmentService.getDepartmentTree(null);

        assertEquals(1, tree.size());
        assertEquals(20L, tree.get(0).getDepartmentId());
        assertEquals(List.of(20L), tree.get(0).getSelfAndAllChildrenIdList());
    }

    @Test
    @DisplayName("查询不存在的部门抛出业务异常")
    void getDepartmentByIdThrowsWhenNotFound() {
        when(departmentMapper.selectDepartmentDetail(99L, ENTERPRISE_ID)).thenReturn(null);

        BusinessException ex = assertThrows(BusinessException.class,
                () -> departmentService.getDepartmentById(99L));

        assertEquals("部门不存在", ex.getMessage());
    }

    @Test
    @DisplayName("新增部门时校验上级部门归属")
    void createDepartmentRejectsForeignParent() {
        DepartmentAddForm form = addForm("调度部", 1, 50L, null);
        when(departmentMapper.selectById(50L)).thenReturn(null);

        BusinessException ex = assertThrows(BusinessException.class,
                () -> departmentService.createDepartment(form));

        assertEquals("上级部门不存在", ex.getMessage());
    }

    @Test
    @DisplayName("新增部门时校验负责人归属")
    void createDepartmentRejectsForeignManager() {
        DepartmentAddForm form = addForm("调度部", 1, 0L, 7L);
        when(employeeMapper.selectCount(any())).thenReturn(0L);

        BusinessException ex = assertThrows(BusinessException.class,
                () -> departmentService.createDepartment(form));

        assertEquals("部门负责人不存在或不属于当前企业", ex.getMessage());
    }

    @Test
    @DisplayName("新增部门写入当前企业并去除名称首尾空格")
    void createDepartmentUsesCurrentEnterprise() {
        DepartmentAddForm form = addForm("  调度部  ", 1, null, null);
        when(departmentMapper.insert(any(Department.class))).thenReturn(1);

        String result = departmentService.createDepartment(form);

        ArgumentCaptor<Department> captor = ArgumentCaptor.forClass(Department.class);
        verify(departmentMapper).insert(captor.capture());
        Department saved = captor.getValue();
        assertEquals("新增成功", result);
        assertEquals("调度部", saved.getName());
        assertEquals(0L, saved.getParentId());
        assertEquals(ENTERPRISE_ID, saved.getEnterpriseId());
        assertNotNull(saved.getCreateTime());
        assertNotNull(saved.getUpdateTime());
    }

    @Test
    @DisplayName("修改部门时拒绝把上级设置为自己的下级")
    void updateDepartmentRejectsCycle() {
        when(departmentMapper.selectById(10L)).thenReturn(departmentEntity(10L, 0L));
        when(departmentMapper.selectById(11L)).thenReturn(departmentEntity(11L, 10L));

        DepartmentUpdateForm form = updateForm(10L, "运输部", 1, 11L, null);

        BusinessException ex = assertThrows(BusinessException.class,
                () -> departmentService.updateDepartment(form));

        assertEquals("上级部门不能是当前部门的下级部门", ex.getMessage());
    }

    @Test
    @DisplayName("修改部门时上级部门不能为空")
    void updateDepartmentRequiresParent() {
        when(departmentMapper.selectById(10L)).thenReturn(departmentEntity(10L, 0L));

        DepartmentUpdateForm form = updateForm(10L, "运输部", 1, null, null);

        BusinessException ex = assertThrows(BusinessException.class,
                () -> departmentService.updateDepartment(form));

        assertEquals("上级部门不能为空", ex.getMessage());
    }

    @Test
    @DisplayName("修改时部门已被并发删除则抛出业务异常")
    void updateDepartmentThrowsWhenRowVanished() {
        when(departmentMapper.selectById(10L)).thenReturn(departmentEntity(10L, 0L));
        when(departmentMapper.updateDepartment(any(Department.class))).thenReturn(0);

        DepartmentUpdateForm form = updateForm(10L, "运输部", 1, 0L, null);

        BusinessException ex = assertThrows(BusinessException.class,
                () -> departmentService.updateDepartment(form));

        assertEquals("部门不存在", ex.getMessage());
    }

    @Test
    @DisplayName("存在子部门时拒绝删除")
    void deleteDepartmentRejectsChildren() {
        when(departmentMapper.selectById(10L)).thenReturn(departmentEntity(10L, 0L));
        when(departmentMapper.countChildDepartments(10L, ENTERPRISE_ID)).thenReturn(1L);

        BusinessException ex = assertThrows(BusinessException.class,
                () -> departmentService.deleteDepartment(10L));

        assertEquals("该部门下存在子部门，无法删除", ex.getMessage());
    }

    @Test
    @DisplayName("存在未删除员工时拒绝删除")
    void deleteDepartmentRejectsEmployees() {
        when(departmentMapper.selectById(10L)).thenReturn(departmentEntity(10L, 0L));
        when(departmentMapper.countChildDepartments(10L, ENTERPRISE_ID)).thenReturn(0L);
        when(departmentMapper.countUndeletedEmployees(10L, ENTERPRISE_ID)).thenReturn(2L);

        BusinessException ex = assertThrows(BusinessException.class,
                () -> departmentService.deleteDepartment(10L));

        assertEquals("该部门下存在未删除员工，无法删除", ex.getMessage());
    }

    @Test
    @DisplayName("无子部门且无员工时允许删除")
    void deleteDepartmentDeletesWhenNoReferences() {
        when(departmentMapper.selectById(10L)).thenReturn(departmentEntity(10L, 0L));
        when(departmentMapper.countChildDepartments(10L, ENTERPRISE_ID)).thenReturn(0L);
        when(departmentMapper.countUndeletedEmployees(10L, ENTERPRISE_ID)).thenReturn(0L);
        when(departmentMapper.deleteById(10L)).thenReturn(1);

        String result = departmentService.deleteDepartment(10L);

        assertEquals("删除成功", result);
        verify(departmentMapper).deleteById(10L);
    }

    private List<DepartmentTreeVO> newDepartments() {
        List<DepartmentTreeVO> departments = new ArrayList<>();
        departments.add(department(10L, 0L, "运输部", 2));
        departments.add(department(11L, 0L, "客服部", 1));
        departments.add(department(12L, 10L, "调度组", 1));
        return departments;
    }

    private DepartmentTreeVO department(Long id, Long parentId, String name, Integer sort) {
        DepartmentTreeVO vo = new DepartmentTreeVO();
        vo.setDepartmentId(id);
        vo.setParentId(parentId);
        vo.setName(name);
        vo.setSort(sort);
        return vo;
    }

    private Department departmentEntity(Long id, Long parentId) {
        Department department = new Department();
        department.setDepartmentId(id);
        department.setParentId(parentId);
        department.setEnterpriseId(ENTERPRISE_ID);
        return department;
    }

    private DepartmentAddForm addForm(String name, Integer sort, Long parentId, Long managerId) {
        DepartmentAddForm form = new DepartmentAddForm();
        form.setName(name);
        form.setSort(sort);
        form.setParentId(parentId);
        form.setManagerId(managerId);
        return form;
    }

    private DepartmentUpdateForm updateForm(Long departmentId, String name, Integer sort,
                                            Long parentId, Long managerId) {
        DepartmentUpdateForm form = new DepartmentUpdateForm();
        form.setDepartmentId(departmentId);
        form.setName(name);
        form.setSort(sort);
        form.setParentId(parentId);
        form.setManagerId(managerId);
        return form;
    }
}
