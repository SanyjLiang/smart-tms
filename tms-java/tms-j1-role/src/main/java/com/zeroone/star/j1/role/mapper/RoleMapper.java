package com.zeroone.star.j1.role.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j1.role.entity.Role;
import org.apache.ibatis.annotations.Param;

/**
 * <p>
 * 角色表 Mapper 接口
 * </p>
 *
 * @author lsj
 * @since 2026-11-18
 */
public interface RoleMapper extends BaseMapper<Role> {

    Long countByEnterpriseAndRoleCode(@Param("enterpriseId") Long enterpriseId,
                                      @Param("roleCode") String roleCode,
                                      @Param("excludeRoleId") Long excludeRoleId);

    Integer selectPlatformFlagByEnterpriseId(@Param("enterpriseId") Long enterpriseId);
}
