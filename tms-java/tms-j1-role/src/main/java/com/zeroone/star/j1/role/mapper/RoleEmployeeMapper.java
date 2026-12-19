package com.zeroone.star.j1.role.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j1.role.entity.RoleEmployee;
import com.zeroone.star.project.vo.j1.role.RoleEmployeeVO;
import org.apache.ibatis.annotations.Param;

import java.util.Collection;
import java.util.List;

/**
 * <p>
 * 角色-员工关联表 Mapper 接口
 * </p>
 *
 * @author lsj
 * @since 2026-11-18
 */
public interface RoleEmployeeMapper extends BaseMapper<RoleEmployee> {

    /**
     * 分页查询指定角色下的员工列表（关联 t_employee）。
     * <p>
     * 一. 按 actualName、loginName、phone 模糊匹配，条件均可选
     * 二. 自动过滤已删除员工（t_employee.deleted_flag = 0）
     * </p>
     *
     * @param page       分页参数
     * @param roleId     角色编号（必填）
     * @param enterpriseId 当前企业编号（必填）
     * @param actualName 员工姓名（可选，模糊）
     * @param loginName  登录帐号（可选，模糊）
     * @param phone      手机号码（可选，模糊）
     * @return 角色员工分页列表
     */
    Page<RoleEmployeeVO> queryRoleEmployeesPage(Page<RoleEmployeeVO> page,
                                                 @Param("roleId") Long roleId,
                                                 @Param("enterpriseId") Long enterpriseId,
                                                 @Param("actualName") String actualName,
                                                 @Param("loginName") String loginName,
                                                 @Param("phone") String phone);

    /**
     * 从给定员工编号集合中筛出真实存在、未删除且未离职的员工编号。
     * <p>用于批量添加员工到角色前的数据校验，避免写入指向不存在员工的脏关联。</p>
     *
     * @param employeeIds 待校验的员工编号集合（调用方需保证非空、无 null）
     * @param enterpriseId 当前企业编号
     * @return 有效的员工编号列表
     */
    List<Long> selectValidEmployeeIds(@Param("employeeIds") Collection<Long> employeeIds,
                                      @Param("enterpriseId") Long enterpriseId);

    List<Long> selectAffectedEmployeeIdsByRoleId(@Param("roleId") Long roleId,
                                                  @Param("enterpriseId") Long enterpriseId);
}
