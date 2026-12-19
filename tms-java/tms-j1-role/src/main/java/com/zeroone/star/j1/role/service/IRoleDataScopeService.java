package com.zeroone.star.j1.role.service;

import com.zeroone.star.j1.role.entity.RoleDataScope;
import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.j1.role.SaveRoleDataScopeDTO;
import com.zeroone.star.project.vo.j1.role.DataScopeOptionVO;
import com.zeroone.star.project.vo.j1.role.RoleDataScopeVO;

import java.util.List;

/**
 * <p>
 * 角色-数据范围 服务类
 * </p>
 *
 * @author lsj
 * @since 2026-11-18
 */
public interface IRoleDataScopeService extends IService<RoleDataScope> {
    List<DataScopeOptionVO> getDataScopeOptions();

    List<RoleDataScopeVO> getRoleDataScope(Long roleId);

    String saveRoleDataScope(SaveRoleDataScopeDTO dto);
}
